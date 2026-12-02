#ifndef DLGEINSTELLUNGEN_H
#define DLGEINSTELLUNGEN_H


#include <qdialog.h>
#include "ui_dlgeinstellungen.h"
#include "definitionen.h"
#include "errormessage.h"
#include <qfiledialog.h>
#include "settings.h"
#include <qmessagebox.h>
#include <qdir.h>


class dlgEinstellungen : public QDialog, public Ui::dlgEinstellungen
{
	Q_OBJECT

public:
	dlgEinstellungen(QWidget *parent = Q_NULLPTR);
	~dlgEinstellungen();

	Settings settings;
	

private:
	void leseSettingDB();
	void schreibeSettingDB();
	void leseSettingsAnzeigen();
	void schreibeSettingsAnzeigen();

	QString DBPfadAlt;
	bool CopyDB;
	bool DarkMode;
	bool state_Darkmode;


private slots:
	void Seitenwechsel(QListWidgetItem * current, QListWidgetItem * previous);
	void on_pushButton_getPath_clicked();
	void accepted();

	

	void on_checkBox_Darkmode_checkStateChanged(Qt::CheckState state);
	void on_checkBox_Kostenblock_checkStateChanged(Qt::CheckState state);


};

#endif // !DLGEINSTELLUNGEN_H
