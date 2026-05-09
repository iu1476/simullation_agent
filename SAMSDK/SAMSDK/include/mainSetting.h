#ifndef _MainSetting_H_
#define _MainSetting_H_

#include <QString>
#include <QStringList>
#include <QVector>
#include <QIcon>
#include <QMap>

class QSettings;

namespace Setting
{
class MainSetting
{

public:
	MainSetting() = default;
	~MainSetting() = default;

	void writeINI(QSettings* seeting);
	void readINI(QSettings* seeting);

	void setWorkingDir(const QString &dir);
	QString getWorkingDir() const;
	void setLanguage(const QString &lang);
	QString getLanguage();
	void setTitle(const QString &title);
	QString getTitle();
	void setBkColorTop(const QColor &color);
	QColor getBkColorTop() const;
	void setBkColorBottom(const QColor &color);
	QColor getBkColorBottom() const;
	//添加最新打开文件
	void appendRecentFile(QString f);
	QStringList getRencentFile();
	//插件
	void setPlugins(QStringList ps);
	QStringList getPlugins();

	void isShowUserGuidance(bool s);
	bool isShowUserGuidance();

	void setLicensePath(const QString & path);
	QString getLicensePath() const;
	QString getSAMPre() const;
	QString getRHSWindow() const;

	bool isShowAnsysInterface() const;

	bool isAddElemWithoutProp() const;
private:
	QString _workingDir;
	QString _language{"English"};
	QString _title;
	QStringList _recentFiles{};
	QString _licensePath;
	QStringList _plugins{};
	bool _showUserGuidance{ true };
	QString _SAMPreFile;
	QString _RHSWindow;
	QColor _bkColorTop;
	QColor _bkColorBottom;
	bool _showAnsysInterface{ false };
	bool _addElemWithoutProp;
};

}


#endif
