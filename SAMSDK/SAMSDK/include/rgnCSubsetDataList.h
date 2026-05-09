#ifndef rgnCSubsetDataList_h
#define rgnCSubsetDataList_h

#include <clsMap2Obj.h>
#include <rgnCSubsetData.h>

// Forward declarations

CLSMAP2OBJ_ITER_DECL(int, rgnCSubsetData, rgnCSubsetDataList);

#define CLS_ATTR_rgnC_SubsetDataList(MEMBER) CLS_ATTR_MAPINT2OBJ(MEMBER, rgnCSubsetDataList)
#define CLS_ATTR_rgnC_SubsetDataList_I(MEMBER) CLS_ATTR_MAPINT2OBJ_I(MEMBER, rgnCSubsetDataList)

#endif
