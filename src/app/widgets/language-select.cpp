// Sane Break is a gentle break reminder that helps you avoid mindlessly skipping breaks
// Copyright (C) 2024-2026 Sane Break developers
// SPDX-License-Identifier: GPL-3.0-or-later

#include "language-select.h"

#include <QApplication>
#include <QComboBox>
#include <QCoreApplication>
#include <QDir>
#include <QEvent>
#include <QFileInfo>
#include <QGuiApplication>
#include <QLibraryInfo>
#include <QList>
#include <QListIterator>
#include <QString>
#include <QStyleOptionSlider>
#include <QTranslator>
#include <QWidget>
#include <QtContainerFwd>
#include <memory>
#include <utility>

#include "config.h"

QList<QTranslator*> LanguageSelect::currentTranslators = {};

void LanguageSelect::setLanguage(QString language) {
  auto translator = std::make_unique<QTranslator>();
  const bool loaded = language.isEmpty()
                          ? translator->load(QLocale::system(), "", "", ":/i18n")
                          : translator->load(language, ":/i18n");
  if (!loaded) {
    if (language == "en") return;
    // Fall back to English
    return setLanguage("en");
  }
  const QString loadedLanguage = translator->language();
  for (QTranslator* translatorToRemove : std::as_const(currentTranslators)) {
    QCoreApplication::removeTranslator(translatorToRemove);
    delete translatorToRemove;
  }
  currentTranslators.clear();
  QCoreApplication::installTranslator(translator.get());
  currentTranslators.append(translator.release());

  QLocale::setDefault(language.isEmpty() ? QLocale::system() : QLocale(language));

  if (!qobject_cast<QGuiApplication*>(QCoreApplication::instance())) return;

  const QLocale qtBaseLocale =
      language.isEmpty()
          ? (loadedLanguage.isEmpty() ? QLocale::system() : QLocale(loadedLanguage))
          : QLocale(language);
  auto qtBaseTranslator = std::make_unique<QTranslator>();
#ifdef BUNDLE_QT_TRANSLATIONS
  const bool qtBaseLoaded =
      qtBaseTranslator->load(qtBaseLocale, "", "", ":/i18n-qtbase");
#else
  QString translatorPath = QLibraryInfo::path(QLibraryInfo::TranslationsPath);
  const bool qtBaseLoaded =
      qtBaseTranslator->load(qtBaseLocale, "qtbase", "_", translatorPath);
#endif
  if (!qtBaseLoaded) {
    qDebug() << "Failed to set Qt base translator" << qtBaseLocale.name();
    return;
  }
  QCoreApplication::installTranslator(qtBaseTranslator.get());
  currentTranslators.append(qtBaseTranslator.release());
}

LanguageSelect::LanguageSelect(QWidget* parent) : QComboBox(parent) {
  addItem(tr("Default"), "");
  QDir dir(":/i18n");
  QStringList fileNames = dir.entryList(QStringList("*.qm"), QDir::Files, QDir::Name);
  QListIterator<QString> i(fileNames);
  QTranslator translator;
  while (i.hasNext()) {
    QFileInfo fileInfo(i.next());
    QString language = fileInfo.baseName();
    if (language == "en")
      addItem("English", language);
    else if (translator.load(language, ":/i18n")) {
      //: This is the name of the current language in the current language
      addItem(translator.translate("LanguageSelect", "English", "current language"),
              language);
    }
  }
  connect(this, &QComboBox::currentIndexChanged, this,
          &LanguageSelect::onLanguageSelect);
}

void LanguageSelect::setSelectedLanguage(QString language) {
  setCurrentIndex(findData(language));
}

void LanguageSelect::onLanguageSelect() {
  QString language = currentData().toString();
  emit languageChanged(language);
  setItemText(0, tr("Default"));
}
