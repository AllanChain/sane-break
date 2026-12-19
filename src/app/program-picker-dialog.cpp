// Sane Break is a gentle break reminder that helps you avoid mindlessly skipping breaks
// Copyright (C) 2024-2026 Sane Break developers
// SPDX-License-Identifier: GPL-3.0-or-later

#include "app/program-picker-dialog.h"

#include <QAbstractItemView>
#include <QDialog>
#include <QDialogButtonBox>
#include <QHash>
#include <QLineEdit>
#include <QList>
#include <QListWidget>
#include <QListWidgetItem>
#include <QPushButton>
#include <QSet>
#include <QString>
#include <QStringList>
#include <QVBoxLayout>
#include <Qt>
#include <algorithm>
#include <utility>

ProgramPickerDialog::ProgramPickerDialog(const QStringList& existingPatterns,
                                         QWidget* parent, Provider provider)
    : QDialog(parent) {
  for (const QString& pattern : existingPatterns) {
    const QString trimmed = pattern.trimmed().toLower();
    if (!trimmed.isEmpty()) this->existingPatterns.insert(trimmed);
  }

  QHash<QString, int> groupIndexByKey;
  rawProcesses = provider ? provider() : QList<RunningProcess>{};
  for (const RunningProcess& proc : std::as_const(rawProcesses)) {
    const QString name = proc.name.trimmed();
    const QString key = name.toLower();
    if (key.isEmpty()) continue;

    auto it = groupIndexByKey.constFind(key);
    int index = 0;
    if (it == groupIndexByKey.constEnd()) {
      index = processGroups.size();
      groupIndexByKey.insert(key, index);
      processGroups.append({name, {}});
    } else {
      index = it.value();
    }

    const QString cmd = proc.commandLine.trimmed();
    if (!cmd.isEmpty() && !processGroups[index].commandLines.contains(cmd)) {
      processGroups[index].commandLines.append(cmd);
    }
  }
  std::sort(processGroups.begin(), processGroups.end(),
            [](const ProcessGroup& a, const ProcessGroup& b) {
              return QString::compare(a.name, b.name, Qt::CaseInsensitive) < 0;
            });

  setWindowTitle(tr("Pick Running Programs"));
  resize(460, 400);

  auto* rootLayout = new QVBoxLayout(this);
  rootLayout->setSpacing(8);

  searchEdit = new QLineEdit(this);
  searchEdit->setObjectName(QStringLiteral("searchEdit"));
  searchEdit->setPlaceholderText(tr("Search running programs…"));
  searchEdit->setClearButtonEnabled(true);
  rootLayout->addWidget(searchEdit);

  processList = new QListWidget(this);
  processList->setObjectName(QStringLiteral("processList"));
  processList->setSelectionMode(QAbstractItemView::ExtendedSelection);
  processList->setUniformItemSizes(true);
  rootLayout->addWidget(processList, 1);

  buttonBox = new QDialogButtonBox(this);
  buttonBox->setObjectName(QStringLiteral("buttonBox"));
  addButton = buttonBox->addButton(tr("Add"), QDialogButtonBox::AcceptRole);
  buttonBox->addButton(QDialogButtonBox::Cancel);
  addButton->setEnabled(false);
  rootLayout->addWidget(buttonBox);

  connect(searchEdit, &QLineEdit::textChanged, this,
          &ProgramPickerDialog::populateList);
  connect(processList, &QListWidget::itemSelectionChanged, this,
          [this]() { addButton->setEnabled(!processList->selectedItems().isEmpty()); });
  connect(processList, &QListWidget::itemDoubleClicked, this,
          [this](QListWidgetItem* item) {
            if (!item || !(item->flags() & Qt::ItemIsEnabled)) return;
            processList->clearSelection();
            item->setSelected(true);
            accept();
          });
  connect(buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
  connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);

  populateList();
  searchEdit->setFocus();
}

QStringList ProgramPickerDialog::selectedPatterns() const {
  QStringList patterns;
  for (const QListWidgetItem* item : processList->selectedItems()) {
    patterns.append(item->data(Qt::UserRole).toString());
  }
  return patterns;
}

void ProgramPickerDialog::populateList() {
  const QString query = searchEdit->text().trimmed();
  processList->clear();

  for (const ProcessGroup& group : std::as_const(processGroups)) {
    const bool matchesName = group.name.contains(query, Qt::CaseInsensitive);
    const bool matchesCommand =
        !matchesName &&
        std::any_of(group.commandLines.cbegin(), group.commandLines.cend(),
                    [&query](const QString& cmd) {
                      return cmd.contains(query, Qt::CaseInsensitive);
                    });
    if (!query.isEmpty() && !matchesName && !matchesCommand) {
      continue;
    }

    const bool alreadyAdded = existingPatterns.contains(group.name.toLower());
    const QString label =
        alreadyAdded ? tr("%1 (already added)").arg(group.name) : group.name;
    auto* item = new QListWidgetItem(label);
    item->setData(Qt::UserRole, group.name);
    if (group.commandLines.isEmpty()) {
      item->setToolTip(group.name);
    } else {
      constexpr int kMaxTooltipLines = 5;
      QStringList shown = group.commandLines.mid(0, kMaxTooltipLines);
      if (group.commandLines.size() > kMaxTooltipLines) {
        shown.append(
            tr("… and %n more", "", group.commandLines.size() - kMaxTooltipLines));
      }
      item->setToolTip(shown.join('\n'));
    }
    if (alreadyAdded) {
      item->setFlags(item->flags() & ~Qt::ItemIsEnabled);
    }
    processList->addItem(item);
  }

  addButton->setEnabled(!processList->selectedItems().isEmpty());
}
