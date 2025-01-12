#include "myqdoublespinbox.h"
#include <qdebug.h>

MyQDoubleSpinBox::MyQDoubleSpinBox(QWidget * parent) : QDoubleSpinBox(parent)
{
}

MyQDoubleSpinBox::~MyQDoubleSpinBox()
{
}

void MyQDoubleSpinBox::keyPressEvent(QKeyEvent * event) {

	qDebug() << "keyPressed: " << event->key();

	if (event->key() == Qt::Key_Shift)
	{
		shift_isPressed = true;
	}

	if (event->key() == Qt::Key_Control)
	{
		control_isPressed = true;
	}

	if (event->key() == Qt::Key_Return) {
		editingFinished();
	}
	else {
		QDoubleSpinBox::keyPressEvent(event);
	}
}

void MyQDoubleSpinBox::keyReleaseEvent(QKeyEvent* event)
{
	qDebug() << "keyRelease: " << event->key();
	if (event->key() == Qt::Key_Shift)
	{
		shift_isPressed = false;
	}
	if (event->key() == Qt::Key_Control)
	{
		control_isPressed = false;
	}
}

void MyQDoubleSpinBox::wheelEvent(QWheelEvent * event)
{
	QPoint numDeg = event->angleDelta();
	//int mx = numDeg.x(); //+480 Rad links | -480 Rad rechts
	int my = numDeg.y(); //+120 vor | -120 zurück
	int oldvalue = this->value();
	int newvalue = 0;
	
	if (my > 0)
	{	
		if (control_isPressed)
		{
			newvalue = oldvalue + 100;
		}
		else if (shift_isPressed)
		{
			newvalue = oldvalue + 10;
		} 
		else
		{
			newvalue = oldvalue + 1;
		}
		this->setValue(newvalue);
	}
	else if (my < 0)
	{
		if (control_isPressed)
		{
			newvalue = oldvalue - 100;
		}
		else if (shift_isPressed)
		{
			newvalue = oldvalue - 10;
		}
		else
		{
			newvalue = oldvalue - 1;
		}
		this->setValue(newvalue);
	}
}

