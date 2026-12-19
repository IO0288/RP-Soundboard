// src/Language.cpp
//----------------------------------
// RP Soundboard Source Code
//----------------------------------

#include "Language.h"

#include <cstring>

#include <QByteArray>
#include <QCoreApplication>
#include <QLocale>
#include <QSettings>
#include <QStringList>
#include <QTranslator>

namespace
{
const char* const kSettingKey = "ui_language";
const char* const kSystemSetting = "system";
const char* const kEnglishSetting = "en";
const char* const kSimplifiedChineseSetting = "zh_CN";

QTranslator* g_appTranslator = nullptr;
QTranslator* g_qtTranslator = nullptr;
QString g_installedLanguageId = QStringLiteral("en");

// Qt 5.15's qt_zh_CN.qm does not contain QPlatformTheme's standard button
// texts, so QDialogButtonBox would still show OK/Cancel. Mark the strings for
// lupdate; the generated catalog overrides those few Qt-owned texts.
[[maybe_unused]] const char* const kQtPlatformThemeSourceTexts[] = {
	QT_TRANSLATE_NOOP("QPlatformTheme", "OK"),
	QT_TRANSLATE_NOOP("QPlatformTheme", "Save"),
	QT_TRANSLATE_NOOP("QPlatformTheme", "Save All"),
	QT_TRANSLATE_NOOP("QPlatformTheme", "Open"),
	QT_TRANSLATE_NOOP("QPlatformTheme", "&Yes"),
	QT_TRANSLATE_NOOP("QPlatformTheme", "Yes to &All"),
	QT_TRANSLATE_NOOP("QPlatformTheme", "&No"),
	QT_TRANSLATE_NOOP("QPlatformTheme", "N&o to All"),
	QT_TRANSLATE_NOOP("QPlatformTheme", "Abort"),
	QT_TRANSLATE_NOOP("QPlatformTheme", "Retry"),
	QT_TRANSLATE_NOOP("QPlatformTheme", "Ignore"),
	QT_TRANSLATE_NOOP("QPlatformTheme", "Close"),
	QT_TRANSLATE_NOOP("QPlatformTheme", "Cancel"),
	QT_TRANSLATE_NOOP("QPlatformTheme", "Discard"),
	QT_TRANSLATE_NOOP("QPlatformTheme", "Help"),
	QT_TRANSLATE_NOOP("QPlatformTheme", "Apply"),
	QT_TRANSLATE_NOOP("QPlatformTheme", "Reset"),
	QT_TRANSLATE_NOOP("QPlatformTheme", "Restore Defaults"),
};

void removeTranslator(QTranslator*& translator)
{
	if (!translator)
		return;

	if (QCoreApplication* app = QCoreApplication::instance())
		app->removeTranslator(translator);
	delete translator;
	translator = nullptr;
}
} // namespace


// Q_INIT_RESOURCE must be used at global scope, not inside a namespace.
static void initLanguageResources()
{
	Q_INIT_RESOURCE(qtres);
}


namespace Language
{
QString settingFromPreference(Preference preference)
{
	switch (preference)
	{
	case Preference::English:
		return QString::fromLatin1(kEnglishSetting);
	case Preference::SimplifiedChinese:
		return QString::fromLatin1(kSimplifiedChineseSetting);
	case Preference::System:
	default:
		return QString::fromLatin1(kSystemSetting);
	}
}


Preference preferenceFromSetting(const QString& setting)
{
	const QString normalized = setting.trimmed().toLower().replace('-', '_');
	if (normalized == QLatin1String(kEnglishSetting))
		return Preference::English;
	if (normalized == QLatin1String("zh_cn"))
		return Preference::SimplifiedChinese;
	return Preference::System;
}


int indexFromPreference(Preference preference)
{
	return static_cast<int>(preference);
}


Preference preferenceFromIndex(int index)
{
	switch (index)
	{
	case static_cast<int>(Preference::English):
		return Preference::English;
	case static_cast<int>(Preference::SimplifiedChinese):
		return Preference::SimplifiedChinese;
	default:
		return Preference::System;
	}
}


QString languageIdForLocale(const QLocale& locale)
{
	if (locale.language() == QLocale::English)
		return QStringLiteral("en");

	if (locale.language() == QLocale::Chinese)
	{
		if (locale.script() == QLocale::TraditionalChineseScript)
			return QString();
		if (locale.script() == QLocale::SimplifiedChineseScript)
			return QStringLiteral("zh_CN");
		if (locale.country() == QLocale::China || locale.country() == QLocale::Singapore)
			return QStringLiteral("zh_CN");
		// A bare "zh" normally means Simplified Chinese in UI language lists.
		if (locale.script() == QLocale::AnyScript && locale.country() == QLocale::AnyCountry)
			return QStringLiteral("zh_CN");
	}

	return QString();
}


QString languageIdForSystem()
{
	const QLocale systemLocale = QLocale::system();
	const QStringList uiLanguages = systemLocale.uiLanguages();
	for (const QString& uiLanguage : uiLanguages)
	{
		const QString languageId = languageIdForLocale(QLocale(uiLanguage));
		if (!languageId.isEmpty())
			return languageId;
	}

	const QString languageId = languageIdForLocale(systemLocale);
	if (!languageId.isEmpty())
		return languageId;
	return QStringLiteral("en");
}


QString languageIdForPreference(Preference preference)
{
	switch (preference)
	{
	case Preference::SimplifiedChinese:
		return QStringLiteral("zh_CN");
	case Preference::English:
		return QStringLiteral("en");
	case Preference::System:
	default:
		return languageIdForSystem();
	}
}


void uninstall()
{
	removeTranslator(g_appTranslator);
	removeTranslator(g_qtTranslator);
	g_installedLanguageId = QStringLiteral("en");
}


QString install(Preference preference)
{
	uninstall();

	QCoreApplication* app = QCoreApplication::instance();
	if (!app)
		return g_installedLanguageId;

	const QString languageId = languageIdForPreference(preference);
	if (languageId == QLatin1String(kEnglishSetting))
		return g_installedLanguageId;

	initLanguageResources();

	QTranslator* appTranslator = new QTranslator();
	if (!appTranslator->load(QStringLiteral(":/i18n/rpsb_%1.qm").arg(languageId)))
	{
		delete appTranslator;
		return g_installedLanguageId;
	}

	// Qt's translations provide standard dialog strings outside RP Soundboard's
	// own translation contexts.
	QTranslator* qtTranslator = new QTranslator();
	if (qtTranslator->load(QStringLiteral(":/i18n/qt_%1.qm").arg(languageId)))
	{
		app->installTranslator(qtTranslator);
		g_qtTranslator = qtTranslator;
	}
	else
	{
		delete qtTranslator;
	}

	app->installTranslator(appTranslator);
	g_appTranslator = appTranslator;
	g_installedLanguageId = languageId;
	return g_installedLanguageId;
}


QString installFromConfig(const QString& configFile)
{
	Preference preference = Preference::System;
	if (!configFile.isEmpty())
	{
		QSettings settings(configFile, QSettings::IniFormat);
		preference = preferenceFromSetting(settings.value(QString::fromLatin1(kSettingKey)).toString());
	}
	return install(preference);
}


QString installedLanguageId()
{
	return g_installedLanguageId;
}


void copyUtf8(char* destination, size_t destinationSize, const QString& text)
{
	if (!destination || destinationSize == 0)
		return;

	QByteArray bytes = text.toUtf8();
	if (static_cast<size_t>(bytes.size()) >= destinationSize)
	{
		bytes.truncate(static_cast<int>(destinationSize - 1));

		// If truncation landed inside a multi-byte sequence, remove its
		// incomplete tail and copy only complete UTF-8 characters.
		int leadIndex = bytes.size() - 1;
		while (leadIndex >= 0 && (static_cast<unsigned char>(bytes.at(leadIndex)) & 0xC0) == 0x80)
			--leadIndex;
		if (leadIndex >= 0)
		{
			const unsigned char lead = static_cast<unsigned char>(bytes.at(leadIndex));
			int expectedLength = 1;
			if ((lead & 0xE0) == 0xC0)
				expectedLength = 2;
			else if ((lead & 0xF0) == 0xE0)
				expectedLength = 3;
			else if ((lead & 0xF8) == 0xF0)
				expectedLength = 4;
			if (bytes.size() - leadIndex < expectedLength)
				bytes.truncate(leadIndex);
		}
	}

	memcpy(destination, bytes.constData(), static_cast<size_t>(bytes.size()));
	destination[bytes.size()] = '\0';
}
} // namespace Language
