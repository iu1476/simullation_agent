#ifndef resLoadBCDescContainer_h
#define resLoadBCDescContainer_h

// Begin local includes
#include <clsMap2Obj.h>
#include <resLoadBCDescription.h>

// Forward declarations

CLSMAP2OBJ_ITER_DECL(int, resLoadBCDescription, resLoadBCDescriptionContainer);

#define CLS_ATTR_res_LoadBCDescriptionContainer(MEMBER) CLS_ATTR_MAPINT2OBJ(MEMBER,res_LoadBCDescriptionContainer)
#define CLS_ATTR_res_LoadBCDescriptionContainer_I(MEMBER) CLS_ATTR_MAPINT2OBJ_I(MEMBER,res_LoadBCDescriptionContainer)

#endif
