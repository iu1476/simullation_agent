#ifndef romAgentMapInt2Obj_h
#define romAgentMapInt2Obj_h

// Begin local includes
#include <romAgentMapKey2Obj.h>
#include <omiBtree.h>
#include <cowBtreeCompare.h>
// End local includes

OMIBTREE_DECL(int, romAgentMapKey2ObjStat, romAgentMapKey2ObjStatMapInt);

typedef romAgentMapKey2Obj<int> romAgentMapInt2Obj;

#endif