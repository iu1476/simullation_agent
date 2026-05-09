#ifndef qryGJobClient_h
#define qryGJobClient_h

#include <qryGKerClntBase.h>

class qryGJobClient : public qryGKerClntBase
{
public:
	qryGJobClient();
	virtual ~qryGJobClient();

public:
	virtual int QryRequestReply(const void*);

	virtual int MethodValueReply(const void*);
};

extern qryGJobClient* jobClientProxy;

#endif