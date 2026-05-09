#ifndef ubiCancelAllModes_h
#define ubiCancelAllModes_h

#include <QString>
#include <omnSimpleCallback.h>

class ubiCancelAllModes : public omnSuccessCallback
{
public:
	ubiCancelAllModes(omnSuccessCallback* cb);
	virtual ~ubiCancelAllModes();

public:
	void execute();
	bool shouldCancel(QString);

public:
	virtual void OperationComplete(bool);

private:
	omnSuccessCallback* cb;
};

#endif