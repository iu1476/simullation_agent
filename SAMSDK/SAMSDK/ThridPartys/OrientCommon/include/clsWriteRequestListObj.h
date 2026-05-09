#ifndef clsWriteRequestListObj_h
#define clsWriteRequestListObj_h

// Begin local includes

#include <typTypeTag.h>

#include <clsAgentRequest.h>

// End local includes

class clsUid;
class clsWriteListObj;

class clsWriteRequestListObj : public clsAgentRequest
{
public:
	clsWriteRequestListObj(clsWriteListObj* agent);

	virtual ~clsWriteRequestListObj();

	virtual clsMementoWrite* MakeWriteObj(typTypeTag cid, const clsUid& uid) const;
	virtual clsMementoWrite* MakeWriteObjWithPtr(typTypeTag cid, const clsUid& uid, const void* objPtr) const;

private:
	clsWriteListObj* m_Agent;
};

#endif