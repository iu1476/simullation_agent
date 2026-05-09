/* -*- mode: c++ -*- */
#ifndef edtGSelectNodeWidget_h
#define edtGSelectNodeWidget_h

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

class EDTGAPI edtGSelectNodeWidget : public QWidget
{
	Q_OBJECT
public:
	// Constructor and destructor:
	edtGSelectNodeWidget(QWidget* parent);
	~edtGSelectNodeWidget();

	void changeBtnLabel(const QString& label);
	void setLineText(const QString& text);
	QString getLineText();

private:
	// Copy constructor and assignment operator with no definitions:
	edtGSelectNodeWidget(const edtGSelectNodeWidget&);
	edtGSelectNodeWidget& operator=(const edtGSelectNodeWidget&);

	void AddToControlArea();
private:
	SAMMainWindow* mainWindow;
	QLineEdit* lineEdit;
	QPushButton *SelectBTN;

	mmgGRemoteModeInstaller edtSelectNodeJModeInstaller;
private slots:
	void selectNode();
};
#endif  