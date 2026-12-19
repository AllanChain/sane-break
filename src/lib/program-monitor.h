// Sane Break is a gentle break reminder that helps you avoid mindlessly skipping breaks
// Copyright (C) 2024-2026 Sane Break developers
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QList>
#include <QObject>
#include <QRegularExpression>
#include <QString>
#include <QStringList>
#include <QTimer>

struct RunningProcess {
  QString name;
  QString commandLine;
};

class RunningProgramsMonitor : public QObject {
  Q_OBJECT

 public:
  explicit RunningProgramsMonitor(QObject* parent = nullptr);
  void startMonitoring();
  void stopMonitoring();
  void setPrograms(const QStringList& programs);

  static QList<RunningProcess> runningProcesses();
  static bool matchesProgram(const RunningProcess& process, const QString& pattern);
  static QStringList matchingPrograms(const QString& pattern,
                                      const QList<RunningProcess>& running);

 signals:
  void programStarted();
  void programStopped();

 private slots:
  void tick();

 private:
  struct CompiledPattern {
    enum class Mode { Invalid, Name, CommandLine };

    Mode mode = Mode::Invalid;
    bool hasExeSuffix = false;
    bool hasAppSuffix = false;
    QRegularExpression regex;

    explicit CompiledPattern(const QString& rawPattern);
    bool isValid() const { return mode != Mode::Invalid; }
    bool matches(const RunningProcess& process) const;
  };

  QTimer* monitorTimer;
  QList<CompiledPattern> compiledPatterns;
  bool previouslySeen = false;
};
