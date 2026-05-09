#ifndef clsAgentMapKey2Obj_T
#define clsAgentMapKey2Obj_T

// Begin local includes
#include <clsAgentMapKey2Obj.h>

template <class K>
clsAgentMapKey2Obj<K>::~clsAgentMapKey2Obj()
{
	// do nothing
}

template <class K>
clsMementoWrite* clsAgentMapKey2Obj<K>::MakeWriteObjWithPtr(const K& key, typTypeTag cid, const clsUid& uid, const void* objPtr)
{
	return MakeWriteObj(key, cid, uid);
}

#endif