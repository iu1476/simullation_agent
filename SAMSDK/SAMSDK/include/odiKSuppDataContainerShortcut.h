#ifndef odiKSuppDataContainerShortcut_h
#define odiKSuppDataContainerShortcut_h

// Begin local includes
#include <ddrShortcut.h>
#include <odiKSuppDataContainer.h>

// Forward declarations
class odiKModel;

ddrSHORTCUT_DECL(odiKSuppDataContainer, odiKSuppDataContainerShortcut);
ddrMEMBER_SHORTCUT_DECL(odiKModel, odiKSuppDataContainer, odiKSuppDataContainerInModelShortcut);

#endif
