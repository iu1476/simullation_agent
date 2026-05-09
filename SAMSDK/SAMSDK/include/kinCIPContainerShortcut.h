#ifndef kinCIPContainerShortcut_h
#define kinCIPContainerShortcut_h

// Begin local includes
#include <ddrShortcut.h>
#include <kinCIPContainer.h>

// Forward declarations
class ddrModel;

ddrSHORTCUT_DECL(kinCIPContainer, kinCIPContainerShortcut);
ddrMEMBER_SHORTCUT_DECL(ddrModel, kinCIPContainer, kinCIPContainerInModelShortcut);

#endif
