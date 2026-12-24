// Sane Break is a gentle break reminder that helps you avoid mindlessly skipping breaks
// Copyright (C) 2024-2026 Sane Break developers
// SPDX-License-Identifier: GPL-3.0-or-later

#include <QCoreApplication>
#include <QElapsedTimer>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLocalServer>
#include <QLocalSocket>
#include <QObject>
#include <QSqlDatabase>
#include <QTest>
#include <future>

#include "core/cli.h"
#include "core/command-ipc.h"
#include "core/flags.h"
#include "dummy.h"
#include "gmock/gmock.h"

using namespace std::chrono_literals;
using testing::NiceMock;

class TestCommand : public QObject {
  Q_OBJECT
 private:
  QObject* depsParent = nullptr;
  DummyAppDependencies deps;

  template <typename T>
  T waitForFuture(std::future<T>& future) {
    while (future.wait_for(10ms) != std::future_status::ready) {
      QCoreApplication::processEvents();
    }
    return future.get();
  }

  void assertJsonObject(const QString& json, QJsonObject* object) {
    QJsonParseError parseError;
    QJsonDocument document = QJsonDocument::fromJson(json.toUtf8(), &parseError);
    QVERIFY2(parseError.error == QJsonParseError::NoError,
             qPrintable(parseError.errorString()));
    QVERIFY2(document.isObject(), qPrintable(json));
    *object = document.object();
  }

 private slots:
  void init() {
    QTest::failOnWarning();
    QLocalServer::removeServer(externalCommandServerName());
    QCoreApplication::setOrganizationName("SaneBreak");
    QCoreApplication::setApplicationName("SaneBreak");
    QCoreApplication::setApplicationVersion("test-version");
    depsParent = new QObject();
    deps = DummyApp::makeDeps(depsParent);
  }

  void cleanup() { delete depsParent; }

  void cli_router_launches_gui_without_arguments() {
    QVERIFY(shouldLaunchGuiForArguments({}));
  }

  void cli_router_launches_gui_for_qt_options() {
    QVERIFY(shouldLaunchGuiForArguments({"-platform", "wayland"}));
  }

  void cli_router_routes_help_and_version_to_cli_path() {
    QVERIFY(!shouldLaunchGuiForArguments({"--help"}));
    QVERIFY(!shouldLaunchGuiForArguments({"-h"}));
    QVERIFY(!shouldLaunchGuiForArguments({"--version"}));
  }

  void cli_executes_help_and_version_locally() {
    for (const QStringList& args : {QStringList{"--help"}, QStringList{"-h"}}) {
      std::optional<CliCommandResult> result = tryExecuteLocalCliCommand(args);
      QVERIFY(result.has_value());
      QVERIFY2(result->ok, qPrintable(result->message));
      QVERIFY2(result->message.contains("break-now"), qPrintable(result->message));
    }

    {
      std::optional<CliCommandResult> result =
          tryExecuteLocalCliCommand({"pause", "--help"});
      QVERIFY(result.has_value());
      QVERIFY2(result->ok, qPrintable(result->message));
      QVERIFY2(result->message.contains("pause"), qPrintable(result->message));
    }

    {
      std::optional<CliCommandResult> result =
          tryExecuteLocalCliCommand({"meeting", "start", "--help"});
      QVERIFY(result.has_value());
      QVERIFY2(result->ok, qPrintable(result->message));
      QVERIFY2(result->message.contains("--for"), qPrintable(result->message));
    }

    for (const QStringList& args :
         {QStringList{"--version"}, QStringList{"pause", "--version"}}) {
      std::optional<CliCommandResult> result = tryExecuteLocalCliCommand(args);
      QVERIFY(result.has_value());
      QVERIFY2(result->ok, qPrintable(result->message));
      QCOMPARE(result->message, QString("Sane Break test-version"));
    }
  }

  void cli_handles_parse_errors_locally() {
    {
      std::optional<CliCommandResult> result = tryExecuteLocalCliCommand({});
      QVERIFY(result.has_value());
      QVERIFY(!result->ok);
      QJsonObject response;
      assertJsonObject(result->message, &response);
      QCOMPARE(response["error"].toString(), QString("expected-command"));
    }

    for (const QStringList& args :
         {QStringList{"unknown"}, QStringList{"meeting", "start"}}) {
      std::optional<CliCommandResult> result = tryExecuteLocalCliCommand(args);
      QVERIFY(result.has_value());
      QVERIFY(!result->ok);
      QJsonObject response;
      assertJsonObject(result->message, &response);
      QCOMPARE(response["error"].toString(), QString("cli-parse-error"));
    }
  }

  void cli_defers_runtime_commands_to_running_instance() {
    QVERIFY(!tryExecuteLocalCliCommand({"pause"}).has_value());
    QVERIFY(!tryExecuteLocalCliCommand({"status"}).has_value());
    QVERIFY(
        !tryExecuteLocalCliCommand({"meeting", "start", "--for", "45m"}).has_value());
  }

  void cli_router_sends_commands_to_running_instance() {
    QVERIFY(!shouldLaunchGuiForArguments({"pause"}));
  }

  void cli_rejects_command_arguments() {
    NiceMock<DummyApp> app(deps);
    app.start();

    CliCommandResult result = executeCliCommand(&app, {"pause", "10m"});
    QVERIFY(!result.ok);
    QJsonObject response;
    assertJsonObject(result.message, &response);
    QCOMPARE(response["error"].toString(), QString("cli-parse-error"));
    QVERIFY2(response["message"].toString().contains("10m"),
             qPrintable(result.message));
    QVERIFY(!app.trayData.pauseReasons);
  }

  void cli_accepts_subcommand_without_arguments() {
    NiceMock<DummyApp> app(deps);
    app.start();

    CliCommandResult result = executeCliCommand(&app, {"pause"});
    QVERIFY2(result.ok, qPrintable(result.message));
    QJsonObject response;
    assertJsonObject(result.message, &response);
    QCOMPARE(response["pauseReasons"].toArray().first().toString(),
             QString("external-control"));
    QCOMPARE(app.trayData.pauseReasons, PauseReason::ExternalControl);
  }

  void cli_accepts_postpone_time_argument_data() {
    QTest::addColumn<QString>("timeArgument");

    QTest::newRow("minutes-suffix") << QString("10m");
    QTest::newRow("bare-minutes") << QString("10");
  }

  void cli_accepts_postpone_time_argument() {
    QFETCH(QString, timeArgument);

    NiceMock<DummyApp> app(deps);
    app.start();

    int secondsToNextBreak = app.trayData.secondsToNextBreak;
    CliCommandResult result = executeCliCommand(&app, {"postpone", timeArgument});

    QVERIFY2(result.ok, qPrintable(result.message));
    QJsonObject response;
    assertJsonObject(result.message, &response);
    QCOMPARE(response["nextBreakSeconds"].toInt(), secondsToNextBreak + 10 * 60);
    QCOMPARE(app.trayData.secondsToNextBreak, secondsToNextBreak + 10 * 60);
  }

  void cli_rejects_invalid_postpone_time() {
    NiceMock<DummyApp> app(deps);
    app.start();

    int secondsToNextBreak = app.trayData.secondsToNextBreak;
    CliCommandResult result = executeCliCommand(&app, {"postpone", "soon"});

    QVERIFY(!result.ok);
    QJsonObject response;
    assertJsonObject(result.message, &response);
    QCOMPARE(response["error"].toString(), QString("invalid-duration"));
    QCOMPARE(response["input"].toString(), QString("soon"));
    QCOMPARE(app.trayData.secondsToNextBreak, secondsToNextBreak);
  }

  void cli_shows_status() {
    NiceMock<DummyApp> app(deps);
    app.start();

    CliCommandResult result = executeCliCommand(&app, {"status"});

    QVERIFY2(result.ok, qPrintable(result.message));
    QJsonObject status;
    assertJsonObject(result.message, &status);
    QCOMPARE(status["mode"].toString(), QString("normal"));
    QCOMPARE(status["isBreaking"].toBool(), false);
    QCOMPARE(status["nextBreakType"].toString(), QString("small"));
    QCOMPARE(status["nextBreakSeconds"].toInt(), 20 * 60);
    QCOMPARE(status["bigBreakEnabled"].toBool(), true);
    QCOMPARE(status["nextBigBreakSeconds"].toInt(), 60 * 60);
    QVERIFY(!app.trayData.pauseReasons);
  }

  void cli_shows_json_status() {
    NiceMock<DummyApp> app(deps);
    app.start();
    app.pauseByExternalControl();

    CliCommandResult result = executeCliCommand(&app, {"status"});

    QVERIFY2(result.ok, qPrintable(result.message));
    QJsonObject status;
    assertJsonObject(result.message, &status);
    QCOMPARE(status["mode"].toString(), QString("paused"));
    QCOMPARE(status["isBreaking"].toBool(), false);
    QCOMPARE(status["nextBreakType"].toString(), QString("small"));
    QCOMPARE(status["pauseReasons"].toArray().first().toString(),
             QString("external-control"));
    QCOMPARE(status["meeting"].toObject()["active"].toBool(), false);
    QCOMPARE(status["focus"].toObject()["active"].toBool(), false);
    QCOMPARE(app.trayData.pauseReasons, PauseReason::ExternalControl);
  }

  // The pause-reason id and its position in the array are both machine-stable schema.
  // flags.h owns the single mapping the CLI status output and the break spans share, so
  // this one assertion guards both consumers against a renamed or reordered id.
  void cli_reports_screen_lock_pause_reason() {
    NiceMock<DummyApp> app(deps);
    app.start();

    emit deps.systemMonitor->pauseRequested(PauseReason::ScreenLock);

    CliCommandResult result = executeCliCommand(&app, {"status"});
    QVERIFY2(result.ok, qPrintable(result.message));
    QJsonObject status;
    assertJsonObject(result.message, &status);
    QCOMPARE(status["mode"].toString(), QString("paused"));
    QJsonArray reasons = status["pauseReasons"].toArray();
    QCOMPARE(reasons.size(), 1);
    QCOMPARE(reasons.at(0).toString(), QString("screen-lock"));

    emit deps.systemMonitor->resumeRequested(PauseReason::ScreenLock);
    QVERIFY(!app.trayData.pauseReasons);
  }

  void cli_starts_meeting() {
    NiceMock<DummyApp> app(deps);
    app.start();

    CliCommandResult result = executeCliCommand(
        &app, {"meeting", "start", "--for", "45m", "--reason", "client call"});

    QVERIFY2(result.ok, qPrintable(result.message));
    QVERIFY(app.trayData.isInMeeting);
    QCOMPARE(app.trayData.meetingSecondsRemaining, 45 * 60);
    QCOMPARE(app.trayData.meetingTotalSeconds, 45 * 60);
  }

  void cli_extends_meeting() {
    NiceMock<DummyApp> app(deps);
    app.start();
    app.startMeeting(10 * 60, "client call");

    CliCommandResult result = executeCliCommand(&app, {"meeting", "extend", "5m"});

    QVERIFY2(result.ok, qPrintable(result.message));
    QCOMPARE(app.trayData.meetingSecondsRemaining, 15 * 60);
    QCOMPARE(app.trayData.meetingTotalSeconds, 15 * 60);
  }

  void cli_ends_meeting_with_break_later() {
    NiceMock<DummyApp> app(deps);
    app.start();
    app.startMeeting(10 * 60, "client call");

    CliCommandResult result =
        executeCliCommand(&app, {"meeting", "end", "--break-later", "2m"});

    QVERIFY2(result.ok, qPrintable(result.message));
    QVERIFY(!app.trayData.isInMeeting);
    QCOMPARE(app.trayData.secondsToNextBreak, 2 * 60);
  }

  void cli_ends_meeting_with_break_now() {
    NiceMock<DummyApp> app(deps);
    app.start();
    app.startMeeting(10 * 60, "client call");

    CliCommandResult result =
        executeCliCommand(&app, {"meeting", "end", "--break-now"});

    QVERIFY2(result.ok, qPrintable(result.message));
    QVERIFY(!app.trayData.isInMeeting);
    QVERIFY(app.trayData.isBreaking);
  }

  void cli_rejects_meeting_commands_when_inactive_data() {
    QTest::addColumn<QStringList>("arguments");

    QTest::newRow("end") << QStringList({"meeting", "end"});
    QTest::newRow("extend") << QStringList({"meeting", "extend", "5m"});
  }

  void cli_rejects_meeting_commands_when_inactive() {
    QFETCH(QStringList, arguments);

    NiceMock<DummyApp> app(deps);
    app.start();

    CliCommandResult result = executeCliCommand(&app, arguments);

    QVERIFY(!result.ok);
    QJsonObject response;
    assertJsonObject(result.message, &response);
    QCOMPARE(response["error"].toString(), QString("meeting-not-active"));
  }

  void cli_rejects_invalid_meeting_duration() {
    NiceMock<DummyApp> app(deps);
    app.start();

    CliCommandResult result =
        executeCliCommand(&app, {"meeting", "start", "--for", "soon"});

    QVERIFY(!result.ok);
    QJsonObject response;
    assertJsonObject(result.message, &response);
    QCOMPARE(response["error"].toString(), QString("invalid-duration"));
    QCOMPARE(response["input"].toString(), QString("soon"));
    QVERIFY(!app.trayData.isInMeeting);
  }

  void cli_starts_focus() {
    deps.preferences->focusSmallEvery->set(10 * 60);
    deps.preferences->focusSmallFor->set(10);
    deps.preferences->focusBigBreakEnabled->set(false);
    NiceMock<DummyApp> app(deps);
    app.start();

    CliCommandResult result = executeCliCommand(
        &app, {"focus", "start", "--for", "25m", "--reason", "deep work"});

    QVERIFY2(result.ok, qPrintable(result.message));
    QVERIFY(app.trayData.isFocusMode);
    QVERIFY(app.trayData.isBreaking);
    QCOMPARE(app.trayData.focusCyclesRemaining, 3);
    QCOMPARE(app.trayData.focusTotalCycles, 3);
  }

  void cli_ends_focus() {
    deps.preferences->focusSmallEvery->set(10 * 60);
    deps.preferences->focusSmallFor->set(10);
    deps.preferences->focusBigBreakEnabled->set(false);
    NiceMock<DummyApp> app(deps);
    app.start();
    app.startFocus(3, "deep work");
    app.advanceToBreakEnd();

    CliCommandResult result = executeCliCommand(&app, {"focus", "end"});

    QVERIFY2(result.ok, qPrintable(result.message));
    QVERIFY(app.trayData.isBreaking);
    app.advanceToBreakEnd();
    QVERIFY(!app.trayData.isFocusMode);
  }

  void cli_rejects_focus_end_during_break() {
    deps.preferences->focusSmallEvery->set(10 * 60);
    deps.preferences->focusSmallFor->set(10);
    deps.preferences->focusBigBreakEnabled->set(false);
    NiceMock<DummyApp> app(deps);
    app.start();
    app.startFocus(3, "deep work");

    CliCommandResult result = executeCliCommand(&app, {"focus", "end"});

    QVERIFY(!result.ok);
    QJsonObject response;
    assertJsonObject(result.message, &response);
    QCOMPARE(response["error"].toString(), QString("focus-end-during-break"));
    QVERIFY(app.trayData.isFocusMode);
  }

  void cli_rejects_focus_start_during_meeting() {
    NiceMock<DummyApp> app(deps);
    app.start();
    app.startMeeting(10 * 60, "client call");

    CliCommandResult result =
        executeCliCommand(&app, {"focus", "start", "--for", "25m"});

    QVERIFY(!result.ok);
    QJsonObject response;
    assertJsonObject(result.message, &response);
    QCOMPARE(response["error"].toString(), QString("focus-during-meeting"));
    QVERIFY(!app.trayData.isFocusMode);
    QVERIFY(app.trayData.isInMeeting);
  }

  void cli_shows_command_help() {
    NiceMock<DummyApp> app(deps);
    app.start();

    CliCommandResult result = executeCliCommand(&app, {"pause", "--help"});
    QVERIFY2(result.ok, qPrintable(result.message));
    QVERIFY2(result.message.contains("pause"), qPrintable(result.message));
    QVERIFY(!app.trayData.pauseReasons);
  }

  void cli_shows_global_help() {
    NiceMock<DummyApp> app(deps);
    app.start();

    CliCommandResult result = executeCliCommand(&app, {"--help"});
    QVERIFY2(result.ok, qPrintable(result.message));
    QVERIFY2(result.message.contains("break-now"), qPrintable(result.message));
  }

  void cli_shows_version() {
    NiceMock<DummyApp> app(deps);
    app.start();

    CliCommandResult result = executeCliCommand(&app, {"--version"});
    QVERIFY2(result.ok, qPrintable(result.message));
    QCOMPARE(result.message, QString("Sane Break test-version"));
  }

  void cli_shows_command_version() {
    NiceMock<DummyApp> app(deps);
    app.start();

    CliCommandResult result = executeCliCommand(&app, {"pause", "--version"});
    QVERIFY2(result.ok, qPrintable(result.message));
    QCOMPARE(result.message, QString("Sane Break test-version"));
    QVERIFY(!app.trayData.pauseReasons);
  }

  void cli_rejects_unknown_command() {
    NiceMock<DummyApp> app(deps);
    app.start();

    CliCommandResult result = executeCliCommand(&app, {"unknown"});
    QVERIFY(!result.ok);
    QJsonObject response;
    assertJsonObject(result.message, &response);
    QCOMPARE(response["error"].toString(), QString("cli-parse-error"));
    QVERIFY2(response["message"].toString().contains("unknown"),
             qPrintable(result.message));
    QVERIFY2(response["message"].toString().contains("break-now"),
             qPrintable(result.message));
  }

  void external_control_pause_round_trip() {
    NiceMock<DummyApp> app(deps);
    app.start();

    app.pauseByExternalControl();
    QCOMPARE(app.trayData.pauseReasons, PauseReason::ExternalControl);

    int secondsToNextBreak = app.trayData.secondsToNextBreak;
    app.advance(1);
    QCOMPARE(app.trayData.secondsToNextBreak, secondsToNextBreak);

    app.resumeFromExternalControl();
    QVERIFY(!app.trayData.pauseReasons);
    app.advance(1);
    QCOMPARE(app.trayData.secondsToNextBreak, secondsToNextBreak - 1);
  }

  void resume_external_control_preserves_other_pause_reasons() {
    NiceMock<DummyApp> app(deps);
    app.start();

    emit deps.systemMonitor->pauseRequested(PauseReason::OnBattery);
    app.pauseByExternalControl();
    QVERIFY(app.trayData.pauseReasons.testFlag(PauseReason::OnBattery));
    QVERIFY(app.trayData.pauseReasons.testFlag(PauseReason::ExternalControl));

    app.resumeFromExternalControl();
    QVERIFY(app.trayData.pauseReasons.testFlag(PauseReason::OnBattery));
    QVERIFY(!app.trayData.pauseReasons.testFlag(PauseReason::ExternalControl));
  }

  void cli_enable_break_clears_all_pause_reasons() {
    NiceMock<DummyApp> app(deps);
    app.start();

    emit deps.systemMonitor->pauseRequested(PauseReason::OnBattery);
    app.pauseByExternalControl();
    QVERIFY(app.trayData.pauseReasons.testFlag(PauseReason::OnBattery));
    QVERIFY(app.trayData.pauseReasons.testFlag(PauseReason::ExternalControl));

    CliCommandResult result = executeCliCommand(&app, {"enable-break"});

    QVERIFY2(result.ok, qPrintable(result.message));
    QVERIFY(!app.trayData.pauseReasons);
  }

  void command_server_dispatches_requests() {
    NiceMock<DummyApp> app(deps);
    app.start();

    CliCommandServer server(&app);
    QString errorMessage;
    if (!server.start(&errorMessage)) {
      QSKIP(qPrintable(QString("QLocalServer unavailable in this environment: %1")
                           .arg(errorMessage)));
    }

    auto pauseFuture =
        std::async(std::launch::async, []() { return sendCliCommand({"pause"}); });
    CliCommandResult pauseResult = waitForFuture(pauseFuture);
    QVERIFY2(pauseResult.ok, qPrintable(pauseResult.message));
    QCOMPARE(app.trayData.pauseReasons, PauseReason::ExternalControl);

    auto resumeFuture =
        std::async(std::launch::async, []() { return sendCliCommand({"resume"}); });
    CliCommandResult resumeResult = waitForFuture(resumeFuture);
    QVERIFY2(resumeResult.ok, qPrintable(resumeResult.message));
    QVERIFY(!app.trayData.pauseReasons);
  }

  void command_server_handles_help_and_version() {
    NiceMock<DummyApp> app(deps);
    app.start();

    CliCommandServer server(&app);
    QString errorMessage;
    if (!server.start(&errorMessage)) {
      QSKIP(qPrintable(QString("QLocalServer unavailable in this environment: %1")
                           .arg(errorMessage)));
    }

    auto helpFuture =
        std::async(std::launch::async, []() { return sendCliCommand({"--help"}); });
    CliCommandResult helpResult = waitForFuture(helpFuture);
    QVERIFY2(helpResult.ok, qPrintable(helpResult.message));
    QVERIFY2(helpResult.message.contains("break-now"), qPrintable(helpResult.message));

    auto versionFuture =
        std::async(std::launch::async, []() { return sendCliCommand({"--version"}); });
    CliCommandResult versionResult = waitForFuture(versionFuture);
    QVERIFY2(versionResult.ok, qPrintable(versionResult.message));
    QCOMPARE(versionResult.message, QString("Sane Break test-version"));
  }

  void command_client_fails_without_server() {
    CliCommandResult result = sendCliCommand({"break-now"}, 100);
    QVERIFY(!result.ok);
    QCOMPARE(result.message, QString("No running Sane Break instance is available."));
  }

  void command_server_name_matches_platform() {
#ifdef Q_OS_WINDOWS
    QVERIFY(
        externalCommandServerName().startsWith(QStringLiteral("\\\\.\\pipe\\LOCAL\\")));
    QVERIFY(externalCommandServerName().contains(
        QStringLiteral("SaneBreak.CommandServer")));
    QVERIFY(!externalCommandServerName().contains(QLatin1Char('/')));
#else
    QVERIFY(externalCommandServerName().endsWith(QStringLiteral(".sock")));
    QVERIFY(
        !externalCommandServerName().contains(QStringLiteral("\\\\.\\pipe\\LOCAL\\")));
#endif
  }

  void cli_rejects_postpone_when_already_postponing() {
    NiceMock<DummyApp> app(deps);
    app.start();
    app.postpone(5 * 60);

    int secondsToNextBreak = app.trayData.secondsToNextBreak;
    CliCommandResult result = executeCliCommand(&app, {"postpone", "5m"});

    QVERIFY(!result.ok);
    QJsonObject response;
    assertJsonObject(result.message, &response);
    QCOMPARE(response["error"].toString(), QString("already-postponing"));
    QCOMPARE(app.trayData.secondsToNextBreak, secondsToNextBreak);
  }

  void cli_rejects_postpone_during_focus() {
    NiceMock<DummyApp> app(deps);
    app.start();
    app.startFocus(2, "deep work");

    CliCommandResult result = executeCliCommand(&app, {"postpone", "5m"});

    QVERIFY(!result.ok);
    QJsonObject response;
    assertJsonObject(result.message, &response);
    QCOMPARE(response["error"].toString(), QString("postpone-during-focus"));
    QVERIFY(app.trayData.isFocusMode);
  }

  void cli_rejects_postpone_during_meeting() {
    NiceMock<DummyApp> app(deps);
    app.start();
    app.startMeeting(10 * 60, "client call");

    CliCommandResult result = executeCliCommand(&app, {"postpone", "5m"});

    QVERIFY(!result.ok);
    QJsonObject response;
    assertJsonObject(result.message, &response);
    QCOMPARE(response["error"].toString(), QString("postpone-during-meeting"));
    QVERIFY(app.trayData.isInMeeting);
  }

  void command_server_does_not_block_on_stalled_client() {
    NiceMock<DummyApp> app(deps);
    app.start();

    CliCommandServer server(&app);
    QString errorMessage;
    if (!server.start(&errorMessage)) {
      QSKIP(qPrintable(QString("QLocalServer unavailable in this environment: %1")
                           .arg(errorMessage)));
    }

    // Hold open a client socket that never sends any bytes.
    QLocalSocket stalledClient;
    stalledClient.connectToServer(externalCommandServerName());
    QVERIFY(stalledClient.waitForConnected(500));
    QCoreApplication::processEvents();

    QElapsedTimer elapsed;
    elapsed.start();
    auto pauseFuture =
        std::async(std::launch::async, []() { return sendCliCommand({"pause"}, 500); });
    CliCommandResult pauseResult = waitForFuture(pauseFuture);
    QVERIFY2(pauseResult.ok, qPrintable(pauseResult.message));
    QVERIFY2(elapsed.elapsed() < 500,
             qPrintable(QString("Server stalled for %1ms").arg(elapsed.elapsed())));
    QCOMPARE(app.trayData.pauseReasons, PauseReason::ExternalControl);
    stalledClient.abort();
  }

  void command_server_handles_fragmented_and_unframed_requests() {
    NiceMock<DummyApp> app(deps);
    app.start();

    CliCommandServer server(&app);
    QString errorMessage;
    if (!server.start(&errorMessage)) {
      QSKIP(qPrintable(QString("QLocalServer unavailable in this environment: %1")
                           .arg(errorMessage)));
    }

    auto sendFragmented = [&](const QByteArray& firstChunk,
                              const QByteArray& secondChunk) {
      QLocalSocket client;
      client.connectToServer(externalCommandServerName());
      if (!client.waitForConnected(500)) return QByteArray();
      client.write(firstChunk);
      client.flush();
      QCoreApplication::processEvents();
      client.write(secondChunk);
      client.flush();
      QElapsedTimer timer;
      timer.start();
      QByteArray response;
      while (!response.contains('\n') && timer.elapsed() < 1000) {
        QCoreApplication::processEvents();
        response += client.readAll();
        QTest::qWait(5);
      }
      return response.trimmed();
    };

    // Unframed JSON split into two writes (no trailing newline).
    QByteArray unframed =
        sendFragmented(R"({"version":1,"argu)", R"(ments":["pause"]})");
    QJsonObject unframedJson;
    assertJsonObject(QString::fromUtf8(unframed), &unframedJson);
    QVERIFY(unframedJson["ok"].toBool());
    QCOMPARE(app.trayData.pauseReasons, PauseReason::ExternalControl);

    // Newline-framed JSON split into two writes.
    QByteArray framed =
        sendFragmented(R"({"version":1,"arguments":)", "[\"resume\"]}\n");
    QJsonObject framedJson;
    assertJsonObject(QString::fromUtf8(framed), &framedJson);
    QVERIFY(framedJson["ok"].toBool());
    QVERIFY(!app.trayData.pauseReasons);
  }

  void command_server_rejects_malformed_and_oversized_requests() {
    NiceMock<DummyApp> app(deps);
    app.start();

    CliCommandServer server(&app);
    QString errorMessage;
    if (!server.start(&errorMessage)) {
      QSKIP(qPrintable(QString("QLocalServer unavailable in this environment: %1")
                           .arg(errorMessage)));
    }

    auto sendRaw = [&](const QByteArray& raw) {
      QLocalSocket client;
      client.connectToServer(externalCommandServerName());
      if (!client.waitForConnected(500)) return QByteArray();
      client.write(raw);
      client.flush();
      QElapsedTimer timer;
      timer.start();
      QByteArray response;
      while (!response.contains('\n') && timer.elapsed() < 1000) {
        QCoreApplication::processEvents();
        response += client.readAll();
        QTest::qWait(5);
      }
      return response.trimmed();
    };

    // Malformed framed JSON receives an immediate error response.
    QJsonObject malformedJson;
    assertJsonObject(QString::fromUtf8(sendRaw("not-json\n")), &malformedJson);
    QVERIFY(!malformedJson["ok"].toBool());

    // Oversized payload (> 64 KiB) is rejected immediately without waiting for newline.
    QJsonObject oversizedJson;
    assertJsonObject(QString::fromUtf8(sendRaw(QByteArray(70 * 1024, 'a'))),
                     &oversizedJson);
    QVERIFY(!oversizedJson["ok"].toBool());

    // Abrupt EOF on malformed unframed JSON cleans up without stalling later clients.
    {
      QLocalSocket badClient;
      badClient.connectToServer(externalCommandServerName());
      QVERIFY(badClient.waitForConnected(500));
      badClient.write("{bad");
      badClient.flush();
      badClient.disconnectFromServer();
      QCoreApplication::processEvents();
    }

    auto statusFuture = std::async(std::launch::async,
                                   []() { return sendCliCommand({"status"}, 500); });
    CliCommandResult statusResult = waitForFuture(statusFuture);
    QVERIFY2(statusResult.ok, qPrintable(statusResult.message));
  }
};

QTEST_MAIN(TestCommand)
#include "test-command.moc"
