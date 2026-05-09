#ifndef gfwRepoFuncInfo_h
#define gfwRepoFuncInfo_h

#include <QObject>

#include <SAMSequenceString.h>

class gfwSwitchCallback;

class gfwRepoFuncInfo : public QObject
{
	Q_OBJECT
public:
	friend class gfwManagementFunctions;
	friend class gfwSwitchCallback;

public:
	gfwRepoFuncInfo();
	virtual ~gfwRepoFuncInfo();

public slots:
	int onCommand(void*);
	void onCmdGetStringValue(QString&);

private:

	QObject* parent; // 8, 1
	int func; // 16, 4
	SAMSequenceString arguments; // 24
	int mode; // 64, 16
	uint options; // 68, 17
	QByteArray slot_name;  // 72, 18 replace uint message id
	QObject* receiver; // 80, 10
	gfwSwitchCallback* callback; // 88, 11
};

#endif