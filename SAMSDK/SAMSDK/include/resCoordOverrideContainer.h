#ifndef resCoordOverrideContainer_h
#define resCoordOverrideContainer_h

// Begin local includes
#include <resCoordOverride.h>
#include <clsMap2Obj.h>

CLSMAP2OBJ_ITER_DECL(QString, resCoordOverride, resCoordOverrideContainer);

#define CLS_ATTR_resCoordOverrideContainer(MEMBER) CLS_ATTR_MAPSTRING2OBJ(MEMBER, resCoordOverrideContainer)
#define CLS_ATTR_resCoordOverrideContainer_I(MEMBER) CLS_ATTR_MAPSTRING2OBJ_I(MEMBER, resCoordOverrideContainer)

#endif
