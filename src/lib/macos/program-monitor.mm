// Sane Break is a gentle break reminder that helps you avoid mindlessly skipping breaks
// Copyright (C) 2024-2026 Sane Break developers
// SPDX-License-Identifier: GPL-3.0-or-later

#include "program-monitor.h"

#include <AppKit/AppKit.h>
#include <unistd.h>

#include <QFileInfo>
#include <QList>
#include <QString>

QList<RunningProcess> RunningProgramsMonitor::runningProcesses() {
  NSWorkspace* sharedWorkspace = [NSWorkspace sharedWorkspace];
  const pid_t selfPid = getpid();
  QList<RunningProcess> results;

  for (NSRunningApplication* app in [sharedWorkspace runningApplications]) {
    if ([app processIdentifier] == selfPid) continue;
    const QString execPath = QString::fromNSString([[app executableURL] path]);
    const QString bundlePath = QString::fromNSString([[app bundleURL] path]);
    const QString cmd = !execPath.isEmpty() ? execPath : bundlePath;
    if (cmd.isEmpty()) continue;

    const QString bundleName = QFileInfo(bundlePath).fileName();
    const QString name = !bundleName.isEmpty() ? bundleName : QFileInfo(cmd).fileName();
    results.append({name, cmd});
  }
  return results;
}
