/* -*- mode: c++ -*- */
#ifndef edtGSelectElementWidget_h
#define edtGSelectElementWidget_h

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

class EDTGAPI edtGSelectElementWidget : public QWidget
{
	Q_OBJECT
public:
	// Constructor and destructor:
	edtGSelectElementWidget(QWidget* parent);
	~edtGSelectElementWidget();

	void changeBtnLabel(const QString& label);
	void setLineText(const QString& text);
	QString getLineText();

private:
	// Copy constructor and assignment operator with no definitions:
	edtGSelectElementWidget(const edtGSelectElementWidget&);
	edtGSelectElementWidget& operator=(const edtGSelectElementWidget&);

	void AddToControlArea();
private:
	SAMMainWindow* mainWindow;
	QLineEdit* lineEdit;
	QPushButton *SelectBTN;

	mmgGRemoteModeInstaller edtSelectElemJModeInstaller;
private slots:
	void selectElem();
};
#endif  