#ifndef odiKElementDataShortcut_h
#define odiKElementDataShortcut_h

// Begin local includes
#include <ddrShortcut.h>

// Forward declarations
class bmeElementData;
class odiKMesh;

ddrSHORTCUT_DECL(bmeElementData, odiKElementDataShortcut);
ddrMEMBER_SHORTCUT_DECL(odiKMesh, bmeElementData, odiKElementDataInMeshShortcut);

#endif
