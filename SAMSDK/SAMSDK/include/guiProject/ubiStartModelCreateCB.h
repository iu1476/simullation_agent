#ifndef ubiStartModelCreateCB_h
#define ubiStartModelCreateCB_h

#include <omnSimpleCallback.h>

#include <QObject>

class ubiModelRepository;

class ubiStartModelCreateCB : public QObject, public omnSuccessCallback
{
	Q_OBJECT

public:
	ubiStartModelCreateCB(ubiModelRepository* repo);
	virtual ~ubiStartModelCreateCB();

public:
	virtual void OperationComplete(bool);

public slots:
	virtual void onCmdGetStringValue(QString&);

private:
	ubiModelRepository* m_repository;
};

#endif