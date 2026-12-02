//
// kompiliert mit 
// Release 6.10.0_msvc2022_64
// Debug 6.10.0_msvc2022_64
// Modules: core;gui;widgets;printsupport;sql;svg;webchannel;webview;positioning;webenginewidgets;pdf

#ifndef SETTINGS_H
#define SETTINGS_H

#include <qsettings.h>
#include <qcoreapplication.h>
#include <qfileinfo.h>
//#include <qwidget.h>
//#include <qmainwindow.h>
#include <qsize.h>
#include <qpoint.h>

class Settings : public QSettings
{
	Q_OBJECT

public:
	explicit Settings(QObject *parent = nullptr);
	~Settings();

	QString getDatabasePath();
	void setDatabasePath(const QString & path);
	void setWindowSize(const QSize & size);
	QSize getWindowSize();
	void setWindowPos(const QPoint & pos);
	QPoint getWindowPos();

	void setDarkMode(const bool& state);
	bool getDarkMode();
	void setAnzeigeKosten(const bool& state);
	bool getAnzeigeKosten();

};


#endif // !SETTINGS_H
