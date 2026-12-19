// Sane Break is a gentle break reminder that helps you avoid mindlessly skipping breaks
// Copyright (C) 2024-2026 Sane Break developers
// SPDX-License-Identifier: GPL-3.0-or-later

#include "program-monitor.h"

#include <unistd.h>

#include <QByteArray>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QList>
#include <QString>
#include <QStringList>

QList<RunningProcess> RunningProgramsMonitor::runningProcesses() {
  const qint64 selfPid = static_cast<qint64>(getpid());
  QList<RunningProcess> results;

  QDir procDir(QStringLiteral("/proc"));
  const QStringList entries = procDir.entryList(QDir::Dirs | QDir::NoDotAndDotDot);
  for (const QString& pidStr : entries) {
    bool ok = false;
    const qint64 pid = pidStr.toLongLong(&ok);
    if (!ok || pid <= 0 || pid == selfPid) continue;

    QFile cmdFile(QStringLiteral("/proc/") + pidStr + QStringLiteral("/cmdline"));
    if (!cmdFile.open(QIODevice::ReadOnly)) continue;
    const QByteArray rawCmd = cmdFile.readAll();
    if (rawCmd.isEmpty()) continue;

    const QList<QByteArray> rawArgs = rawCmd.split('\0');
    QStringList args;
    args.reserve(rawArgs.size());
    for (const QByteArray& arg : rawArgs) {
      if (!arg.isEmpty()) args.append(QString::fromLocal8Bit(arg));
    }
    if (args.isEmpty()) continue;

    QString arg0 = args.first().trimmed();
    const bool isWindowsDrivePath = arg0.size() >= 3 && arg0[0].isLetter() &&
                                    arg0[1] == ':' &&
                                    (arg0[2] == '\\' || arg0[2] == '/');
    const bool looksRewritten = arg0.isEmpty() || arg0.startsWith('-') ||
                                arg0.startsWith('(') ||
                                (arg0.contains(':') && !isWindowsDrivePath);

    QString name;
    if (!looksRewritten) {
      arg0.replace('\\', '/');
      name = QFileInfo(arg0).fileName().trimmed();
    }
    if (name.isEmpty()) {
      QFile commFile(QStringLiteral("/proc/") + pidStr + QStringLiteral("/comm"));
      if (commFile.open(QIODevice::ReadOnly)) {
        name = QString::fromLocal8Bit(commFile.readAll()).trimmed();
      }
    }
    if (name.isEmpty()) continue;

    results.append({name, args.join(' ')});
  }
  return results;
}
