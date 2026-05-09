#ifndef odiKPartContainerShortcut_h
#define odiKPartContainerShortcut_h

// Begin local includes
#include <ddrShortcut.h>
#include <odiKPartContainerFwd.h>

// Forward declarations
class odiKModel;

ddrSHORTCUT_DECL(odiKPartContainer, odiKPartContainerShortcut);
ddrMEMBER_SHORTCUT_DECL(odiKModel, odiKPartContainer, odiKPartContainerInModelShortcut);

#endif