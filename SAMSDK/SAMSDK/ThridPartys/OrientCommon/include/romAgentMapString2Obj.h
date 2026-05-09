#ifndef romAgentMapString2Obj_h
#define romAgentMapString2Obj_h

// Begin local includes
#include <QString>
#include <romAgentMapKey2Obj.h>
#include <cowBtreeCompare.h>
// End local includes

OMIBTREE_DECL(QString, romAgentMapKey2ObjStat, romAgentMapKey2ObjStatMapStr);

typedef romAgentMapKey2Obj<QString> romAgentMapString2Obj;

#endif