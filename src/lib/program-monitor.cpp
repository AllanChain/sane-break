// Sane Break is a gentle break reminder that helps you avoid mindlessly skipping breaks
// Copyright (C) 2024-2026 Sane Break developers
// SPDX-License-Identifier: GPL-3.0-or-later

#include "program-monitor.h"

#include <QFileInfo>
#include <QList>
#include <QObject>
#include <QRegularExpression>
#include <QString>
#include <QStringList>
#include <QTimer>
#include <QUrl>
#include <Qt>
#include <algorithm>
#include <utility>

namespace {

QString wildcardToRegex(const QString& pattern) {
  const QStringList parts = pattern.split('*', Qt::KeepEmptyParts);
  QStringList escaped;
  escaped.reserve(parts.size());
  for (const QString& part : parts) {
    escaped.append(QRegularExpression::escape(part));
  }
  return escaped.join(QStringLiteral(".*"));
}

QString normalizeSlashes(QString path) {
  path.replace('\\', '/');
  while (path.size() > 1 && path.endsWith('/')) {
    path.chop(1);
  }
  return path;
}

}  // namespace

RunningProgramsMonitor::CompiledPattern::CompiledPattern(const QString& rawPattern) {
  QString pat = rawPattern.trimmed();
  if (pat.isEmpty()) return;

  if (pat.startsWith(QLatin1String("file://"), Qt::CaseInsensitive)) {
    const QString localPath = QUrl(pat).toLocalFile();
    if (!localPath.isEmpty()) pat = localPath;
  }

  pat = normalizeSlashes(pat);
  if (pat.isEmpty()) return;

  const bool hasSlash = pat.contains('/');
  const bool hasSpace =
      std::any_of(pat.cbegin(), pat.cend(), [](QChar ch) { return ch.isSpace(); });
  const bool isAppBundle = pat.endsWith(QLatin1String(".app"), Qt::CaseInsensitive);

  if (!hasSlash && (!hasSpace || isAppBundle)) {
    mode = Mode::Name;
    hasExeSuffix = pat.endsWith(QLatin1String(".exe"), Qt::CaseInsensitive);
    hasAppSuffix = isAppBundle;
    regex = QRegularExpression(
        QStringLiteral("^") + wildcardToRegex(pat) + QStringLiteral("$"),
        QRegularExpression::CaseInsensitiveOption);
  } else {
    mode = Mode::CommandLine;
    regex = QRegularExpression(wildcardToRegex(pat),
                               QRegularExpression::CaseInsensitiveOption);
  }
}

bool RunningProgramsMonitor::CompiledPattern::matches(
    const RunningProcess& process) const {
  auto matchesName = [this](const QString& candidate) {
    if (candidate.isEmpty()) return false;
    if (regex.match(candidate).hasMatch()) return true;
    if (!hasExeSuffix &&
        candidate.endsWith(QLatin1String(".exe"), Qt::CaseInsensitive) &&
        regex.match(candidate.chopped(4)).hasMatch()) {
      return true;
    }
    return !hasAppSuffix &&
           candidate.endsWith(QLatin1String(".app"), Qt::CaseInsensitive) &&
           regex.match(candidate.chopped(4)).hasMatch();
  };

  switch (mode) {
    case Mode::Invalid:
      return false;
    case Mode::CommandLine: {
      const QString target =
          !process.commandLine.isEmpty() ? process.commandLine : process.name;
      if (target.isEmpty()) return false;
      return regex.match(normalizeSlashes(target)).hasMatch();
    }
    case Mode::Name: {
      const QString name = process.name.trimmed();
      if (matchesName(name)) return true;
      // On macOS, let both "Zoom.app" and its inner binary name "zoom.us" match.
      if (name.endsWith(QLatin1String(".app"), Qt::CaseInsensitive) &&
          !process.commandLine.isEmpty()) {
        return matchesName(QFileInfo(normalizeSlashes(process.commandLine)).fileName());
      }
      return false;
    }
  }
  return false;
}

RunningProgramsMonitor::RunningProgramsMonitor(QObject* parent)
    : QObject(parent), monitorTimer(new QTimer(this)) {
  connect(monitorTimer, &QTimer::timeout, this, &RunningProgramsMonitor::tick);
}

void RunningProgramsMonitor::startMonitoring() { monitorTimer->start(5000); }
void RunningProgramsMonitor::stopMonitoring() { monitorTimer->stop(); }

void RunningProgramsMonitor::setPrograms(const QStringList& programs) {
  compiledPatterns.clear();
  compiledPatterns.reserve(programs.size());
  for (const QString& entry : programs) {
    CompiledPattern compiled(entry);
    if (compiled.isValid()) {
      compiledPatterns.append(std::move(compiled));
    }
  }
  if (compiledPatterns.isEmpty()) {
    if (previouslySeen) {
      previouslySeen = false;
      emit programStopped();
    }
    return;
  }
  tick();
}

bool RunningProgramsMonitor::matchesProgram(const RunningProcess& process,
                                            const QString& pattern) {
  return CompiledPattern(pattern).matches(process);
}

QStringList RunningProgramsMonitor::matchingPrograms(
    const QString& pattern, const QList<RunningProcess>& running) {
  QStringList matches;
  const CompiledPattern compiled(pattern);
  if (!compiled.isValid()) return matches;
  for (const RunningProcess& proc : running) {
    if (compiled.matches(proc)) {
      matches.append(!proc.commandLine.isEmpty() ? proc.commandLine : proc.name);
    }
  }
  return matches;
}

void RunningProgramsMonitor::tick() {
  if (compiledPatterns.isEmpty()) return;

  bool currentlySeen = false;
  for (const RunningProcess& process : runningProcesses()) {
    for (const CompiledPattern& pattern : std::as_const(compiledPatterns)) {
      if (pattern.matches(process)) {
        currentlySeen = true;
        break;
      }
    }
    if (currentlySeen) break;
  }
  if (!previouslySeen && currentlySeen) emit programStarted();
  if (previouslySeen && !currentlySeen) emit programStopped();
  previouslySeen = currentlySeen;
}
