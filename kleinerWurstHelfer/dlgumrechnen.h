#ifndef DLGUMRECHNEN_H
#define DLGUMRECHNEN_H


#include <qdialog.h>
#include <ui_dlgumrechnen.h>
#include <qstandarditemmodel.h>
#include "myqdoublespinbox.h"
#include <qtablewidget.h>



class dlgUmrechnen  : public QDialog, public Ui::dlgUmrechnen
{
    Q_OBJECT


public:
    dlgUmrechnen(QWidget *parent = Q_NULLPTR);
    ~dlgUmrechnen();

    void setLabelGesamtmasse(int wert);
    void setLabelProzent(double wert);
    void neueZeileZutaten(int id, QString zutat, double proz);
    QList<double> getBerechnungen();

private:
    


private slots:
    void berechneProzentVerteilung(double wert);


};

#endif // !DLGUMRECHNEN_H
