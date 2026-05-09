#ifndef gfwSwitchCallback_h
#define gfwSwitchCallback_h

#include <QObject>
#include <omnSimpleCallback.h>
#include <SAMSequenceString.h>

class gfwManagementFunctions;
class gfwRepoFuncInfo;

class gfwSwitchCallback : public QObject, public omnSuccessCallback
{
	Q_OBJECT

public:
	gfwSwitchCallback(
		gfwManagementFunctions* funcs, 
		uint func, 
		const SAMSequenceString& seq,
		gfwRepoFuncInfo* info
	);

	virtual ~gfwSwitchCallback();

	void setFunction(uint func, const SAMSequenceString& seq);

public:
	virtual void OperationComplete(bool sucess);

public slots:
	void onCmdComplete(bool);

private:
	gfwManagementFunctions* m_functions; // 24, 3
	int m_func; // 32, 8
	SAMSequenceString m_arguments; // 40
	gfwRepoFuncInfo* m_info; // 80, 10
};

#endif