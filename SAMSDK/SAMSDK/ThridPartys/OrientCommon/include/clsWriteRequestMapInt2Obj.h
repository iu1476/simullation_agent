#ifndef clsWriteRequestMapInt2Obj_h
#define clsWriteRequestMapInt2Obj_h

// Begin local includes

#include <typTypeTag.h>

#include <clsAgentRequest.h>

// End local includes

class clsUid;
class clsWriteMapInt2Obj;

class clsWriteRequestMapInt2Obj : public clsAgentRequest
{
public:
	clsWriteRequestMapInt2Obj(clsWriteMapInt2Obj* agent, int key);

	virtual ~clsWriteRequestMapInt2Obj();

	virtual clsMementoWrite* MakeWriteObj(typTypeTag cid, const clsUid& uid) const;
	virtual clsMementoWrite* MakeWriteObjWithPtr(typTypeTag cid, const clsUid& uid, const void* objPtr) const;

private:
	clsWriteMapInt2Obj* m_Agent; // 8, 1
	int m_Key; // 16, 4
};

#endif