#ifndef kmaCMaterialContainer_h
#define kmaCMaterialContainer_h

// Description:  Material container and iterator definition

// Begin local includes
#include <mdlMapString2ObjCow.h>
#include <cowArrayCOW.h>
//Forward declarations
class kmaCMaterial;
COWARRAYCOW2_DECL(kmaCMaterial, cowVirtual);
// Definition
MDLMAP_STRING_2_OBJ_COW_DECL(kmaCMaterial, kmaCMaterialContainer);

#endif
