#ifndef clsAgentRequest_h
#define clsAgentRequest_h

#include <typTypeTag.h>

// End local includes

class clsUid;
class clsMementoWrite;

class clsAgentRequest
{
public:
	virtual ~clsAgentRequest();

	virtual clsMementoWrite* MakeWriteObj(typTypeTag cid, const clsUid& uid) const = 0;
	virtual clsMementoWrite* MakeWriteObjWithPtr(typTypeTag cid, const clsUid& uid, const void* objPtr) const;

private:
};

#endif