#ifndef odiKAssemblyContainerShortcut_h
#define odiKAssemblyContainerShortcut_h

//
// Begin local includes
//
#include <ddrShortcut.h>
#include <odiKAssemblyContainerFwd.h>

//
// Forward declarations
//
class odiKModel;

ddrSHORTCUT_DECL(odiKAssemblyContainer, odiKAssemblyContainerShortcut);
ddrMEMBER_SHORTCUT_DECL(odiKModel, odiKAssemblyContainer, odiKAssemblyContainerInModelShortcut);

#endif