#pragma once
#include <QProcess>

class Monitor : public QObject
{
	Q_OBJECT
public:
	Monitor(QProcess* kerProcess, QProcess* guiProcess);
	virtual ~Monitor() {}

public slots:
	void checkApp(QProcess::ProcessState state);
	void onKerReadyReadStdOutput();
	void onKerReadyReadStdError();
	void onGuiReadyReadStdOutput();
	void onGuiReadyReadStdError();

signals:
	void appExit();

private:
	QProcess* ker;
	QProcess* gui;
};
