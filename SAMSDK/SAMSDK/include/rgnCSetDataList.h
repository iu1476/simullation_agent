#ifndef rgnCSetDataList_h
#define rgnCSetDataList_h

// Begin local includes
#include <cowArrayCOW.h>
#include <clsMap2Obj.h>
#include <rgnCSetData.h>

// Forward Declarations
class rgnCSetData;
COWARRAYCOW2_DECL(rgnCSetData, cowVirtual);


CLSMAP2OBJ_ITER_DECL(int, rgnCSetData, rgnCSetDataList);

#define CLS_ATTR_rgnCSetDataList(MEMBER) CLS_ATTR_MAPINT2OBJ(MEMBER, rgnCSetDataList)
#define CLS_ATTR_rgnCSetDataList_I(MEMBER) CLS_ATTR_MAPINT2OBJ_I(MEMBER, rgnCSetDataList)


#endif
