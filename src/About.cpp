// src/About.cpp
//----------------------------------
// RP Soundboard Source Code
// Copyright (c) 2015 Marius Graefe
// All rights reserved
// Contact: rp_soundboard@mgraefe.de
//----------------------------------


#include "About.h"
#include "buildinfo.h"

// Import from ffmpeg
extern "C" const char* av_version_info();


AboutQt::AboutQt(QWidget* parent) :
	QWidget(parent, Qt::Window | Qt::WindowTitleHint /*| Qt::CustomizeWindowHint*/ | Qt::WindowCloseButtonHint),
	ui(new Ui::AboutQt)
{
	const char* ffmpeg_version = av_version_info();
	ui->setupUi(this);
	ui->l_version->setText(
		QString(buildinfo_getPluginVersion()) + "\n" +
		tr("Build on %1 %2").arg(buildinfo_getBuildDate(), buildinfo_getBuildTime()) + "\n" +
		tr("FFmpeg version: %1").arg(ffmpeg_version ? QString::fromUtf8(ffmpeg_version) : tr("unknown")) + "\n" +
		tr("Linked against Qt %1").arg(QString::fromLatin1(QT_VERSION_STR))
	);
	setFixedSize(size());
}


AboutQt::~AboutQt()
{
	delete ui;
}
