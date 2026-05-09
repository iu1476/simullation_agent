/* -*- mode: c++ -*- */
#ifndef visGSelectNodeWidget_h
#define visGSelectNodeWidget_h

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

class EDTGAPI visGSelectNodeWidget : public QWidget
{
	Q_OBJECT
public:
	// Constructor and destructor:
	visGSelectNodeWidget(QWidget* parent);
	~visGSelectNodeWidget();

	void changeBtnLabel(const QString& label);
	void setLineText(const QString& text);
	QString getLineText();

private:
	// Copy constructor and assignment operator with no definitions:
	visGSelectNodeWidget(const visGSelectNodeWidget&);
	visGSelectNodeWidget& operator=(const visGSelectNodeWidget&);

	void AddToControlArea();
private:
	SAMMainWindow* mainWindow;
	QLineEdit* lineEdit;
	QPushButton *SelectBTN;

	mmgGRemoteModeInstaller* visSelectNodeJModeInstaller;
private slots:
	void selectNode();
};
#endif  