#include "dlgumrechnen.h"


dlgUmrechnen::dlgUmrechnen(QWidget *parent) : QDialog(parent)
{
    setupUi(this);
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);

    // Summenzeile
    int _labelhigh = 25;
    label_Gesamtmasse->setMaximumHeight(_labelhigh);
    label_GesamtmasseWert->setMaximumHeight(_labelhigh);
    label_Prozentzahl->setMaximumHeight(_labelhigh);
    label_ProzentzahlWert->setMaximumHeight(_labelhigh);
    setLabelGesamtmasse(0);
    setLabelProzent(0.0);

    //tableWidget_Umrechnen_Zutaten->setVerticalHeader(false);
    tableWidget_Umrechnen_Zutaten->verticalHeader()->setVisible(false);
    tableWidget_Umrechnen_Zutaten->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tableWidget_Umrechnen_Zutaten->setColumnHidden(0, true); //id
    tableWidget_Umrechnen_Zutaten->setColumnWidth(1, 150);
    tableWidget_Umrechnen_Zutaten->setColumnWidth(2, 100);
    tableWidget_Umrechnen_Zutaten->setColumnWidth(3, 100);
    tableWidget_Umrechnen_Zutaten->setFocusPolicy(Qt::NoFocus);
    tableWidget_Umrechnen_Zutaten->setSelectionMode(QAbstractItemView::NoSelection);
    //disconnect(tableWidget_Umrechnen_Zutaten->horizontalHeader(), SIGNAL(sectionPressed(int)), tableWidget_Umrechnen_Zutaten, SLOT(selectColumn(int)));
}


dlgUmrechnen::~dlgUmrechnen()
{
    
}

void dlgUmrechnen::setLabelGesamtmasse(int wert)
{
    QString _swert = QString::number(wert);
    label_GesamtmasseWert->setText(_swert);

}

void dlgUmrechnen::setLabelProzent(double wert)
{
    QString _swert = QString::number(wert,'f',1);
    label_ProzentzahlWert->setText(_swert);

}

void dlgUmrechnen::neueZeileZutaten(int id, QString zutat, double proz)
{
    int n = tableWidget_Umrechnen_Zutaten->rowCount();
    tableWidget_Umrechnen_Zutaten->setRowCount(n + 1);
    //Col ID
    tableWidget_Umrechnen_Zutaten->setItem(n, 0, new QTableWidgetItem(QString::number(id)));
    //Col Zutat
    tableWidget_Umrechnen_Zutaten->setItem(n, 1, new QTableWidgetItem(zutat));
    //Col Menge
    MyQDoubleSpinBox* spinBox_Menge = new MyQDoubleSpinBox();
    spinBox_Menge->setAlignment(Qt::AlignHCenter);
    spinBox_Menge->setMinimum(0);
    spinBox_Menge->setMaximum(9999);
    spinBox_Menge->setDecimals(0);
    spinBox_Menge->setSingleStep(1);
    spinBox_Menge->setValue(0);
    
    tableWidget_Umrechnen_Zutaten->setCellWidget(n, 2, spinBox_Menge);
    tableWidget_Umrechnen_Zutaten->setItem(n, 2, new QTableWidgetItem(spinBox_Menge->value()));
    //col Prozent
    QTableWidgetItem* prozent_item = new QTableWidgetItem();
    prozent_item->setTextAlignment(Qt::AlignHCenter);
    prozent_item->setText("0.0");
    tableWidget_Umrechnen_Zutaten->setItem(n, 3, prozent_item);


    connect(spinBox_Menge, SIGNAL(valueChanged(double)), this, SLOT(berechneProzentVerteilung(double)));
    
}

QList<double> dlgUmrechnen::getBerechnungen()
{
    QList<double> prozente;
    int n = tableWidget_Umrechnen_Zutaten->rowCount();
    double *prozent = new double[n];
    //erste Position Gesammtmasse
    prozente.append(QString(label_GesamtmasseWert->text()).toDouble());
    //weiter Pos Prozenanteile
    for (int j = 0; j < n; j++)
    {
        prozent[j] = QString(tableWidget_Umrechnen_Zutaten->item(j, 3)->text()).toDouble();
        prozente.append(prozent[j]);
        
    }


    delete[] prozent;
    return prozente;
}


void dlgUmrechnen::berechneProzentVerteilung(double wert)
{
    int n = tableWidget_Umrechnen_Zutaten->rowCount();
    double *menge = new double[n];
    double *prozent = new double[n];
    double gesmasse = 0.0;
    double gesprozent = 0.0;
    int teilm = 0;

    for (int i = 0; i < n; i++)
    {
        QDoubleSpinBox *spinBox_Menge = (QDoubleSpinBox*)tableWidget_Umrechnen_Zutaten->cellWidget(i, 2);
        //Menge g
        menge[i] = spinBox_Menge->value();
        gesmasse += menge[i];
    }

    for (int j = 0; j < n; j++)
    {
        prozent[j] = 100 / gesmasse * menge[j];
    }

    for (int k = 0; k < n; k++)
    {
        tableWidget_Umrechnen_Zutaten->item(k, 3)->setText(QString::number(prozent[k],'f',1));
        gesprozent += prozent[k];
    }

    setLabelGesamtmasse(gesmasse);
    setLabelProzent(gesprozent);
    //label_GesamtmasseWert->setText(QString::number(gesmasse));
    //label_ProzentzahlWert->setText(QString::number(gesprozent));
    
    delete[] menge;
    delete[] prozent;

}
