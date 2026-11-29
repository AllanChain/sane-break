// Sane Break is a gentle break reminder that helps you avoid mindlessly skipping breaks
// Copyright (C) 2026 Sane Break developers
// SPDX-License-Identifier: GPL-3.0-or-later

#include <QApplication>
#include <QCheckBox>
#include <QComboBox>
#include <QImage>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLineEdit>
#include <QPointer>
#include <QPushButton>
#include <QSettings>
#include <QSignalSpy>
#include <QSpinBox>
#include <QSystemTrayIcon>
#include <QTemporaryDir>
#include <QTemporaryFile>
#include <QTest>
#include <QTimer>
#include <memory>

#include "app/break-window.h"
#include "app/pref-controller.h"
#include "app/pref-window.h"
#include "app/tray.h"
#include "config.h"
#include "core/app.h"
#include "core/flags.h"
#include "core/preferences.h"
#include "lib/hook-runner.h"

class TestPrefWindow : public QObject {
  Q_OBJECT

 private:
  SanePreferences* makePreferences(QTemporaryFile& tempFile, QObject* parent) {
    if (!tempFile.open()) qFatal("Failed to open temporary preferences file");
    return new SanePreferences(
        new QSettings(tempFile.fileName(), QSettings::IniFormat, parent), parent);
  }

  int openBreakWindowCount() {
    int count = 0;
    for (QWidget* w : QApplication::topLevelWidgets()) {
      if (qobject_cast<BreakWindow*>(w) && w->isVisible()) count++;
    }
    return count;
  }

 private slots:
  void controller_holder_owns_and_destroys_controllers() {
    QTemporaryFile tempFile;
    QObject root;
    SanePreferences* prefs = makePreferences(tempFile, &root);

    QCheckBox checkBox;
    QSpinBox spinBox;
    auto holder = std::make_unique<ControllerHolder>();
    QPointer<PrefControllerBase> checkCtrl = holder->add(
        PrefGroup::Schedule,
        new PrefController<QCheckBox, bool>(&checkBox, prefs->bigBreakEnabled));
    QPointer<PrefControllerBase> spinCtrl =
        holder->add(PrefGroup::Schedule,
                    new PrefController<QSpinBox, int>(&spinBox, prefs->smallFor));

    QCOMPARE(checkCtrl->parent(), holder.get());
    QCOMPARE(spinCtrl->parent(), holder.get());

    holder.reset();
    QVERIFY(checkCtrl.isNull());
    QVERIFY(spinCtrl.isNull());
  }

  void controller_holder_tracks_dirty_save_and_reload() {
    QTemporaryFile tempFile;
    QObject root;
    SanePreferences* prefs = makePreferences(tempFile, &root);
    prefs->smallFor->set(20);

    QSpinBox spinBox;
    spinBox.setRange(1, 300);
    ControllerHolder holder;
    holder.add(PrefGroup::Schedule,
               new PrefController<QSpinBox, int>(&spinBox, prefs->smallFor));
    QSignalSpy dirtySpy(&holder, &ControllerHolder::dirtyChanged);

    holder.load();
    QCOMPARE(spinBox.value(), 20);
    QVERIFY(!holder.isDirty);

    spinBox.setValue(35);
    QVERIFY(holder.isDirty);
    QCOMPARE(dirtySpy.count(), 1);
    QCOMPARE(dirtySpy.last().at(0).toBool(), true);
    QCOMPARE(prefs->smallFor->get(), 20);

    holder.reloadDirty();
    QCOMPARE(spinBox.value(), 20);
    QVERIFY(!holder.isDirty);

    spinBox.setValue(45);
    QVERIFY(holder.isDirty);
    holder.save();
    QVERIFY(!holder.isDirty);
    QCOMPARE(prefs->smallFor->get(), 45);
  }

  void preference_window_destroys_all_controllers() {
    QTemporaryFile tempFile;
    QObject root;
    SanePreferences* prefs = makePreferences(tempFile, &root);

    auto window = std::make_unique<PreferenceWindow>(prefs);
    QList<PrefControllerBase*> rawControllers =
        window->findChildren<PrefControllerBase*>();
    QVERIFY(rawControllers.size() >= 40);

    QList<QPointer<PrefControllerBase>> tracked;
    for (PrefControllerBase* ctrl : rawControllers) {
      QVERIFY(ctrl->parent() != nullptr);
      tracked.append(ctrl);
    }

    window.reset();
    for (const auto& ctrl : tracked) {
      QVERIFY(ctrl.isNull());
    }
  }

  void sync_big_break_enabled_toggles_all_four_tabs() {
    QTemporaryFile tempFile;
    QObject root;
    SanePreferences* prefs = makePreferences(tempFile, &root);

    PreferenceWindow window(prefs);
    window.show();
    QCoreApplication::processEvents();

    auto* bigBreakEnabled = window.findChild<QCheckBox*>("bigBreakEnabled");
    auto* bigBreakAfterBox = window.findChild<QSpinBox*>("bigBreakAfterBox");
    auto* autoCloseBig = window.findChild<QCheckBox*>("autoCloseWindowAfterBigBreak");
    auto* bigBgColor = window.findChild<QLineEdit*>("bigBackgroundColor");
    auto* bigShowClock = window.findChild<QCheckBox*>("bigBreakShowClock");
    auto* bigStartBell = window.findChild<QComboBox*>("bigStartBellSelect");
    QVERIFY(bigBreakEnabled && bigBreakAfterBox && autoCloseBig && bigBgColor &&
            bigShowClock && bigStartBell);

    bigBreakEnabled->setChecked(false);
    QVERIFY(!bigBreakAfterBox->isEnabled());
    QVERIFY(!autoCloseBig->isEnabled());
    QVERIFY(!bigBgColor->isEnabled());
    QVERIFY(!bigShowClock->isEnabled());
    QVERIFY(!bigStartBell->isEnabled());

    bigBreakEnabled->setChecked(true);
    QVERIFY(bigBreakAfterBox->isEnabled());
    QVERIFY(autoCloseBig->isEnabled());
    QVERIFY(bigBgColor->isEnabled());
    QVERIFY(bigShowClock->isEnabled());
    QVERIFY(bigStartBell->isEnabled());
  }

  void preview_cancels_on_reclick_close_and_destroy() {
    QTemporaryFile tempFile;
    QObject root;
    SanePreferences* prefs = makePreferences(tempFile, &root);

    auto window = std::make_unique<PreferenceWindow>(prefs);
    window->show();
    QCoreApplication::processEvents();

    auto* previewButton = window->findChild<QPushButton*>("previewButton");
    QVERIFY(previewButton != nullptr);
    int screenCount = QGuiApplication::screens().size();

    // Re-clicking Preview destroys the previous preview instead of stacking windows.
    emit previewButton->pressed();
    QCoreApplication::processEvents();
    QCOMPARE(openBreakWindowCount(), screenCount);

    emit previewButton->pressed();
    QCoreApplication::processEvents();
    QCOMPARE(openBreakWindowCount(), screenCount);

    // Closing PreferenceWindow stops the preview and closes break windows.
    window->close();
    QCoreApplication::processEvents();
    QCOMPARE(openBreakWindowCount(), 0);

    // Destroying PreferenceWindow mid-preview cleans up safely with no dangling timers.
    window->show();
    QCoreApplication::processEvents();
    emit previewButton->pressed();
    QCoreApplication::processEvents();
    QCOMPARE(openBreakWindowCount(), screenCount);

    window.reset();
    QCoreApplication::processEvents();
    QCOMPARE(openBreakWindowCount(), 0);
  }

  void hook_script_pref_and_runner() {
    QTemporaryFile tempFile;
    QObject root;
    SanePreferences* prefs = makePreferences(tempFile, &root);

    PreferenceWindow window(prefs);
    window.show();
    QCoreApplication::processEvents();

    auto* hookScriptPath = window.findChild<QLineEdit*>("hookScriptPath");
    auto* clearHookScript = window.findChild<QPushButton*>("clearHookScript");
    auto* saveButton = window.findChild<QPushButton*>("saveButton");
    QVERIFY(hookScriptPath && clearHookScript && saveButton);

#if defined(LINUX_DIST_FLATPAK) || defined(SANE_APP_STORE)
    QVERIFY(!hookScriptPath->isVisible());
#else
    hookScriptPath->setText("/usr/bin/true");
    emit saveButton->pressed();
    QCOMPARE(prefs->hookScript->get(), QString("/usr/bin/true"));

    emit clearHookScript->pressed();
    emit saveButton->pressed();
    QCOMPARE(prefs->hookScript->get(), QString(""));

    QTemporaryDir tempDir;
    QVERIFY(tempDir.isValid());
    QString outPath = tempDir.filePath("out.txt");
    QString scriptPath = tempDir.filePath("hook.sh");

    QFile scriptFile(scriptPath);
    QVERIFY(scriptFile.open(QIODevice::WriteOnly | QIODevice::Text));
    scriptFile.write("#!/bin/sh\n");
    scriptFile.write(
        "printf '%s|%s|%s' \"$1\" \"$SANE_BREAK_EVENT\" "
        "\"$SANE_BREAK_TYPE\" > \"$SANE_TEST_OUT\"\n");
    scriptFile.close();
    QVERIFY(QFile::setPermissions(scriptPath, QFileDevice::ReadOwner |
                                                  QFileDevice::WriteOwner |
                                                  QFileDevice::ExeOwner));

    runHookScript(scriptPath, "break-fullscreen",
                  {{"SANE_BREAK_TYPE", "big"}, {"SANE_TEST_OUT", outPath}});

    QTRY_VERIFY_WITH_TIMEOUT(QFileInfo(outPath).size() > 0, 2000);
    QFile resultFile(outPath);
    QVERIFY(resultFile.open(QIODevice::ReadOnly));
    QCOMPARE(QString::fromUtf8(resultFile.readAll()),
             QString("break-fullscreen|break-fullscreen|big"));

    // Customize hook reads stdin JSON and outputs override JSON on stdout
    QString customizeScriptPath = tempDir.filePath("customize.sh");
    QString stdinDumpPath = tempDir.filePath("stdin.json");
    {
      QFile f(customizeScriptPath);
      QVERIFY(f.open(QIODevice::WriteOnly | QIODevice::Text));
      f.write("#!/bin/sh\n");
      f.write("cat > \"$SANE_STDIN_DUMP\"\n");
      f.write(
          "printf '{\"message\":{\"fullScreen\":\"%s:%s\"}}' "
          "\"$SANE_BREAK_EVENT\" \"$SANE_BREAK_DURATION\"\n");
      f.close();
      QVERIFY(QFile::setPermissions(customizeScriptPath, QFileDevice::ReadOwner |
                                                             QFileDevice::WriteOwner |
                                                             QFileDevice::ExeOwner));
    }

    QJsonObject inputJson = {
        {"message", QJsonObject{{"fullScreen", "Original"}}},
    };
    QJsonObject resultJson = runCustomizeHookScript(
        customizeScriptPath, "break-customize", inputJson,
        {{"SANE_BREAK_DURATION", "30"}, {"SANE_STDIN_DUMP", stdinDumpPath}});
    QCOMPARE(resultJson["message"].toObject()["fullScreen"].toString(),
             QString("break-customize:30"));

    QFile stdinFile(stdinDumpPath);
    QVERIFY(stdinFile.open(QIODevice::ReadOnly));
    QJsonDocument dumpedDoc = QJsonDocument::fromJson(stdinFile.readAll());
    QCOMPARE(dumpedDoc.object(), inputJson);

    // Empty stdout on exit code 0 is a silent no-op
    QCOMPARE(runCustomizeHookScript("/usr/bin/true", "break-customize", inputJson),
             QJsonObject());

    // Invalid JSON and timeout return empty object gracefully
    QString badJsonScript = tempDir.filePath("bad-json.sh");
    {
      QFile f(badJsonScript);
      QVERIFY(f.open(QIODevice::WriteOnly | QIODevice::Text));
      f.write("#!/bin/sh\nprintf 'not-json'\n");
      f.close();
      QVERIFY(QFile::setPermissions(badJsonScript, QFileDevice::ReadOwner |
                                                       QFileDevice::WriteOwner |
                                                       QFileDevice::ExeOwner));
    }
    QCOMPARE(runCustomizeHookScript(badJsonScript, "break-customize", inputJson),
             QJsonObject());

    QString slowScript = tempDir.filePath("slow.sh");
    {
      QFile f(slowScript);
      QVERIFY(f.open(QIODevice::WriteOnly | QIODevice::Text));
      f.write("#!/bin/sh\nsleep 5\n");
      f.close();
      QVERIFY(QFile::setPermissions(slowScript, QFileDevice::ReadOwner |
                                                    QFileDevice::WriteOwner |
                                                    QFileDevice::ExeOwner));
    }
    QCOMPARE(runCustomizeHookScript(slowScript, "break-customize", inputJson, {}, 50),
             QJsonObject());
#endif
  }

  void tray_icon_style_pref_validation_and_ui() {
    QTemporaryFile tempFile;
    QVERIFY(tempFile.open());
    {
      QSettings raw(tempFile.fileName(), QSettings::IniFormat);
      raw.setValue("ui/tray-icon-style", "not-a-valid-style");
      raw.sync();
    }

    QObject root;
    auto* prefs = new SanePreferences(
        new QSettings(tempFile.fileName(), QSettings::IniFormat, &root), &root);
    QCOMPARE(prefs->trayIconStyle->get(), QString("color"));

    PreferenceWindow window(prefs);
    window.show();
    QCoreApplication::processEvents();

    auto* combo = window.findChild<QComboBox*>("trayIconStyle");
    auto* saveButton = window.findChild<QPushButton*>("saveButton");
    auto* defaultsButton = window.findChild<QPushButton*>("defaultsButton");
    auto* tabInterfaceButton = window.findChild<QPushButton*>("tabInterfaceButton");
    QVERIFY(combo && saveButton && defaultsButton && tabInterfaceButton);

    QCOMPARE(combo->currentData().toString(), QString("color"));
    QVERIFY(combo->count() >= 2);

    combo->setCurrentIndex(1);
    QString selectedStyle = combo->currentData().toString();
    QVERIFY(selectedStyle != "color");
    emit saveButton->pressed();
    QCOMPARE(prefs->trayIconStyle->get(), selectedStyle);

    // Switch to Interface tab and restore defaults.
    emit tabInterfaceButton->released();
    emit defaultsButton->pressed();
    QCOMPARE(combo->currentData().toString(), QString("color"));
    emit saveButton->pressed();
    QCOMPARE(prefs->trayIconStyle->get(), QString("color"));
  }

  void tray_icon_monochrome_spec_and_rendering() {
    TrayData active{};
    active.secondsToNextBreak = 600;
    active.secondsFromLastBreakToNext = 1200;
    active.bigBreakEnabled = true;
    active.smallBreaksBeforeBigBreak = 1;

    TrayIconSpec colorSpec = trayIconSpec(active, TrayIconStyle::Color);
    QCOMPARE(colorSpec.baseIcon, QString(":/images/icon.png"));
    QVERIFY(!colorSpec.tint.has_value());
    QVERIFY(!colorSpec.isMask);
    QVERIFY(colorSpec.arc.has_value());
    QVERIFY(!colorSpec.dot.has_value());

    TrayIconSpec lightSpec = trayIconSpec(active, TrayIconStyle::MonochromeLight);
    QCOMPARE(lightSpec.baseIcon, QString(":/images/icon-symbolic.png"));
    QVERIFY(lightSpec.tint.has_value());
    QCOMPARE(*lightSpec.tint, QColor(255, 255, 255));
    QVERIFY(!lightSpec.isMask);
    QVERIFY(lightSpec.arc.has_value());
    QCOMPARE(lightSpec.arc->light, QColor(255, 255, 255));
    QCOMPARE(lightSpec.arc->dark.alpha(), 77);

    QImage lightImg = renderTrayIcon(lightSpec).toImage();
    QCOMPARE(lightImg.size(), QSize(256, 256));
    // Active arc on left side (90..270 deg for 50% ratio) should be opaque white.
    QColor leftArcPixel = lightImg.pixelColor(8, 128);
    QCOMPARE(leftArcPixel.red(), 255);
    QCOMPARE(leftArcPixel.green(), 255);
    QCOMPARE(leftArcPixel.blue(), 255);
    QCOMPARE(leftArcPixel.alpha(), 255);
    // Unfilled track on right side should be translucent white.
    QColor rightTrackPixel = lightImg.pixelColor(248, 128);
    QCOMPARE(rightTrackPixel.red(), 255);
    QVERIFY(rightTrackPixel.alpha() > 50 && rightTrackPixel.alpha() < 120);

    // Dark monochrome tints pixels black.
    TrayIconSpec darkSpec = trayIconSpec(active, TrayIconStyle::MonochromeDark);
    QImage darkImg = renderTrayIcon(darkSpec).toImage();
    QColor darkArcPixel = darkImg.pixelColor(8, 128);
    QCOMPARE(darkArcPixel.red(), 0);
    QCOMPARE(darkArcPixel.green(), 0);
    QCOMPARE(darkArcPixel.blue(), 0);
    QCOMPARE(darkArcPixel.alpha(), 255);

    // Big break next adds monochrome dot with clear halo.
    TrayData bigNext = active;
    bigNext.smallBreaksBeforeBigBreak = 0;
    TrayIconSpec bigSpec = trayIconSpec(bigNext, TrayIconStyle::MonochromeLight);
    QVERIFY(bigSpec.dot.has_value());
    QVERIFY(bigSpec.dotHalo);
    QImage bigImg = renderTrayIcon(bigSpec).toImage();
    QCOMPARE(bigImg.pixelColor(212, 44).alpha(), 255);

    // Paused monochrome hides arc and dims eye opacity.
    TrayData paused = active;
    paused.pauseReasons = PauseReason::Idle;
    TrayIconSpec pausedSpec = trayIconSpec(paused, TrayIconStyle::MonochromeLight);
    QVERIFY(!pausedSpec.arc.has_value());
    QVERIFY(!pausedSpec.dot.has_value());
    QVERIFY(pausedSpec.tint.has_value());
    QVERIFY(pausedSpec.tint->alphaF() < 0.6f);
    QImage pausedImg = renderTrayIcon(pausedSpec).toImage();
    QCOMPARE(pausedImg.pixelColor(8, 128).alpha(), 0);
    int maxAlpha = 0;
    for (int y = 0; y < pausedImg.height(); ++y) {
      for (int x = 0; x < pausedImg.width(); ++x) {
        maxAlpha = std::max(maxAlpha, pausedImg.pixelColor(x, y).alpha());
      }
    }
    QVERIFY(maxAlpha > 80 && maxAlpha < 150);

    // MonochromeAuto sets Qt mask flag on macOS only.
    QIcon autoIcon =
        renderTrayQIcon(trayIconSpec(active, TrayIconStyle::MonochromeAuto));
#ifdef Q_OS_MAC
    QVERIFY(autoIcon.isMask());
#else
    QVERIFY(!autoIcon.isMask());
#endif
  }

  void status_tray_updates_icon_on_style_change_while_paused() {
    QTemporaryFile tempFile;
    QObject root;
    SanePreferences* prefs = makePreferences(tempFile, &root);

    StatusTray tray(prefs, &root);
    auto* sysTray = tray.findChild<QSystemTrayIcon*>();
    QVERIFY(sysTray != nullptr);

    TrayData paused{};
    paused.secondsToNextBreak = 600;
    paused.secondsFromLastBreakToNext = 1200;
    paused.pauseReasons = PauseReason::ExternalControl;
    tray.update(paused);

    QImage colorPaused = sysTray->icon().pixmap(64, 64).toImage();
    prefs->trayIconStyle->set("monochrome-light");
    QImage monoPaused = sysTray->icon().pixmap(64, 64).toImage();

    QVERIFY(colorPaused != monoPaused);
  }
};

QTEST_MAIN(TestPrefWindow)
#include "test-pref-window.moc"
