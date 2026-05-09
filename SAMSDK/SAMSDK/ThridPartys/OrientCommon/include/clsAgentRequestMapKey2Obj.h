#ifndef clsAgentRequestMapKey2Obj_h
#define clsAgentRequestMapKey2Obj_h

// Begin local includes

#include <typTypeTag.h>

#include <clsAgentRequest.h>

// End local includes

class clsUid;

template <class K>
class clsAgentMapKey2Obj;

template <class K>
class clsAgentRequestMapKey2Obj : public clsAgentRequest
{
public:
	clsAgentRequestMapKey2Obj(clsAgentMapKey2Obj<K>* agent, K key);

	virtual ~clsAgentRequestMapKey2Obj();

	virtual clsMementoWrite* MakeWriteObj(typTypeTag cid, const clsUid& uid) const;
	virtual clsMementoWrite* MakeWriteObjWithPtr(typTypeTag cid, const clsUid& uid, const void* objPtr) const;

private:
	clsAgentMapKey2Obj<K>* m_Agent;
	K m_Key;
};

#endif