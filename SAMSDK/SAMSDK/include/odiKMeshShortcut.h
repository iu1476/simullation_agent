#ifndef odiKMeshShortcut_h
#define odiKMeshShortcut_h

// Begin local includes
#include <ddrShortcut.h>
#include <odiKMeshContainerFwd.h>

// Forward declarations
class odiKMesh;

ddrSHORTCUT_DECL(odiKMesh, odiKMeshShortcut);
ddrSEQUENCE_SHORTCUT_DECL(odiKMeshContainer, odiKMesh, odiKMeshInMeshContainerShortcut);

#endif
