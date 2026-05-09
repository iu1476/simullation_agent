#ifndef kmaCMaterialShortcut_h
#define kmaCMaterialShortcut_h

// Begin local includes
#include <ddrShortcut.h>
// Forward declarations
class kmaCMaterial;

template <class A> class mdlMapString2ObjCow;
typedef class mdlMapString2ObjCow<kmaCMaterial> kmaCMaterialContainer;

ddrSHORTCUT_DECL(kmaCMaterial, kmaCMaterialShortcut);
ddrDICTIONARY_SHORTCUT_DECL(kmaCMaterialContainer, kmaCMaterial, kmaCMaterialInMaterialContainerShortcut);

#endif