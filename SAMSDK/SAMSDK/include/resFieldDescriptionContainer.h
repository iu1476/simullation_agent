#ifndef resFieldDescriptionContainer_h
#define resFieldDescriptionContainer_h

// Begin local includes
#include <clsMap2Obj.h>
#include <resFieldDescription.h>
// Forward declarations

CLSMAP2OBJ_ITER_DECL(int, resFieldDescription, resFieldDescriptionContainer);

#define CLS_ATTR_resFieldDescriptionContainer(MEMBER) CLS_ATTR_MAPINT2OBJ(MEMBER, resFieldDescriptionContainer)
#define CLS_ATTR_resFieldDescriptionContainer_I(MEMBER) CLS_ATTR_MAPINT2OBJ_I(MEMBER, resFieldDescriptionContainer)

#endif
