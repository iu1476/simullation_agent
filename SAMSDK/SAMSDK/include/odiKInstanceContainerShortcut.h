#ifndef odiKInstanceContainerShortcut_h
#define odiKInstanceContainerShortcut_h

//
// Begin local includes
//
#include <ddrShortcut.h>
#include <odiKInstanceContainerFwd.h>

//
// Forward declarations
//
class odiKAssembly;

ddrSHORTCUT_DECL(odiKInstanceContainer, odiKInstanceContainerShortcut);
ddrMEMBER_SHORTCUT_DECL(odiKAssembly, odiKInstanceContainer, odiKInstanceContainerInAssemblyShortcut);

#endif