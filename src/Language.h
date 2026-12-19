// src/Language.h
//----------------------------------
// RP Soundboard Source Code
//----------------------------------

#pragma once

#include <cstddef>
#include <QString>

class QLocale;

namespace Language
{
// The numeric values are also used as stable combo box indices in MainWindow.
enum class Preference
{
	System = 0,
	English = 1,
	SimplifiedChinese = 2,
};

QString settingFromPreference(Preference preference);
Preference preferenceFromSetting(const QString& setting);
int indexFromPreference(Preference preference);
Preference preferenceFromIndex(int index);

// Returns an empty string when the locale is not supported.
QString languageIdForLocale(const QLocale& locale);
QString languageIdForSystem();
QString languageIdForPreference(Preference preference);

// Installs the Qt translators for the requested preference. English is the
// built-in fallback. Returns the language id that is actually active.
QString install(Preference preference);
QString installFromConfig(const QString& configFile);
void uninstall();
QString installedLanguageId();

// Copies UTF-8 into a fixed-size TeamSpeak buffer. Text longer than the
// buffer is truncated at a complete Unicode character boundary.
void copyUtf8(char* destination, size_t destinationSize, const QString& text);
} // namespace Language
