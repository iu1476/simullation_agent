#ifndef cnvGMakeCurrentCB_h
#define cnvGMakeCurrentCB_h

#include <QString>
#include <omnSimpleCallback.h>

class cmdGCommandDoneCB;

class cnvGMakeCurrentCB : public omnSuccessCallback
{
public:
	cnvGMakeCurrentCB(QString, cmdGCommandDoneCB*);
	virtual ~cnvGMakeCurrentCB();

	virtual void OperationComplete(bool sucess);

private:
	QString cmd;
	cmdGCommandDoneCB* cb;
};

#endif