#ifndef odiKMeshContainerShortcut_h
#define odiKMeshContainerShortcut_h

//
// Begin local includes
//
#include <ddrShortcut.h>
#include <odiKMeshContainerFwd.h>

//
// Forward declarations
//
class odiKModel;

ddrSHORTCUT_DECL(odiKMeshContainer, odiKMeshContainerShortcut);
ddrMEMBER_SHORTCUT_DECL(odiKModel, odiKMeshContainer, odiKMeshContainerInModelShortcut);

#endif
