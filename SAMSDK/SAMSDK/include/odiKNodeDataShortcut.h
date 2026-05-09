#ifndef odiKNodeDataShortcut_h
#define odiKNodeDataShortcut_h

// Begin local includes
#include <ddrShortcut.h>

// Forward declarations
class bmeNodeData;
class odiKMesh;

ddrSHORTCUT_DECL(bmeNodeData, odiKNodeDataShortcut);
ddrMEMBER_SHORTCUT_DECL(odiKMesh, bmeNodeData, odiKNodeDataInMeshShortcut);

#endif