#ifndef clsWriteRequestMapString2Obj_h
#define clsWriteRequestMapString2Obj_h

// Begin local includes

#include <typTypeTag.h>
#include <clsAgentRequest.h>

// End local includes

class QString;
class clsUid;
class clsWriteMapString2Obj;

class clsWriteRequestMapString2Obj : public clsAgentRequest
{
public:
	clsWriteRequestMapString2Obj(clsWriteMapString2Obj* agent, const QString& key);

	virtual ~clsWriteRequestMapString2Obj();

	virtual clsMementoWrite* MakeWriteObj(typTypeTag cid, const clsUid& uid) const;
	virtual clsMementoWrite* MakeWriteObjWithPtr(typTypeTag cid, const clsUid& uid, const void* objPtr) const;

private:
	clsWriteMapString2Obj* m_Agent;
	const QString& m_Key;
};

#endif