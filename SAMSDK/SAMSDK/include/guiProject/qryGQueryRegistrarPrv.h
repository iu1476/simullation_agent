#ifndef qryGQueryRegistrarPrv_h
#define qryGQueryRegistrarPrv_h

#include <qryGGuiSrvrBase.h>
#include <omuPrimitive.h>

class qryGQueryRegistrarPrv : public qryGGuiSrvrBase
{
	friend class qryGQueryRegistrarRole;
	friend class qryGJobClient;

	qryGQueryRegistrarPrv();

public:
	virtual ~qryGQueryRegistrarPrv();

	virtual int QryPathEvent(const void*);

	virtual int QryInclusivePathEvent(const void*);

	virtual int QryRegisterEvent(const void*);

	virtual int QryEvalStartEvent(const void*);

	virtual int QryEvalEndEvent(const void*);

private:
	int m_count; // 40, 10
	int m_inclusiveCount; // 44, 11
	omuPrimitive* qryReply; // 48, 6
	omuPrimitive* methodValueReply; // 56, 7
};

extern qryGQueryRegistrarPrv* prv;

#endif