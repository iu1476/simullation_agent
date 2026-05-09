/* -*- mode: c++ -*- */
#ifndef visGSelectElemWidget_h
#define visGSelectElemWidget_h

#include <edtGAPI.h>
#include <SAMApp.h>
#include <SAMMainWindow.h>

#include <mmgGRemoteModeInstaller.h>

#include <QWidget>
#include <QFormLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTextEdit>
#include <QPushButton>

class QFormLayout;
class QVBoxLayout;
class QHBoxLayout;
class QTextEdit;
class QPushButton;

class EDTGAPI visGSelectElemWidget : public QWidget
{
	Q_OBJECT
public:
	// Constructor and destructor:
	visGSelectElemWidget(QWidget* parent);
	~visGSelectElemWidget();

	void changeBtnLabel(const QString& label);
	void setLineText(const QString& text);
	QString getLineText();

private:
	// Copy constructor and assignment operator with no definitions:
	visGSelectElemWidget(const visGSelectElemWidget&);
	visGSelectElemWidget& operator=(const visGSelectElemWidget&);

	void AddToControlArea();
private:
	SAMMainWindow* mainWindow;
	QLineEdit* lineEdit;
	QPushButton *SelectBTN;

	mmgGRemoteModeInstaller* visSelectElemJModeInstaller;
private slots:
	void selectElement();
};
#endif  