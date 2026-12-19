// Sane Break is a gentle break reminder that helps you avoid mindlessly skipping breaks
// Copyright (C) 2024-2026 Sane Break developers
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QDialog>
#include <QList>
#include <QSet>
#include <QString>
#include <QStringList>
#include <functional>

#include "lib/program-monitor.h"

class QDialogButtonBox;
class QLineEdit;
class QListWidget;
class QPushButton;
class QWidget;

class ProgramPickerDialog : public QDialog {
  Q_OBJECT

 public:
  using Provider = std::function<QList<RunningProcess>()>;

  explicit ProgramPickerDialog(
      const QStringList& existingPatterns = {}, QWidget* parent = nullptr,
      Provider provider = RunningProgramsMonitor::runningProcesses);

  QStringList selectedPatterns() const;
  const QList<RunningProcess>& fetchedProcesses() const { return rawProcesses; }

 private:
  struct ProcessGroup {
    QString name;
    QStringList commandLines;
  };

  void populateList();

  QSet<QString> existingPatterns;
  QList<RunningProcess> rawProcesses;
  QList<ProcessGroup> processGroups;

  QLineEdit* searchEdit = nullptr;
  QListWidget* processList = nullptr;
  QDialogButtonBox* buttonBox = nullptr;
  QPushButton* addButton = nullptr;
};
