#ifndef resFieldContainer_h
#define resFieldContainer_h

// Begin local includes
#include <clsMap2Obj.h>
#include <resField.h>

CLSMAP2OBJ_ITER_DECL(int, resField, resFieldContainer);

#define CLS_ATTR_res_FieldContainer(MEMBER) CLS_ATTR_MAPINT2OBJ(MEMBER, resFieldContainer)
#define CLS_ATTR_res_FieldContainer_I(MEMBER) CLS_ATTR_MAPINT2OBJ_I(MEMBER, resFieldContainer)

#endif
