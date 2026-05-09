#ifndef resLoadBCBaseContainer_h
#define resLoadBCBaseContainer_h

// Begin local includes
#include <clsMap2Obj.h>
#include <resLoadBCBase.h>

// Forward declarations

CLSMAP2OBJ_ITER_DECL(int, resLoadBCBase, resLoadBCBaseContainer);

#define CLS_ATTR_resLoadBCBaseContainer(MEMBER) CLS_ATTR_MAPINT2OBJ(MEMBER, resLoadBCBaseContainer)
#define CLS_ATTR_resLoadBCBaseContainer_I(MEMBER) CLS_ATTR_MAPINT2OBJ_I(MEMBER, resLoadBCBaseContainer)

#endif