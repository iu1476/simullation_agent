#ifndef resCoordOverrideContShortcut_h
#define resCoordOverrideContShortcut_h

// Begin local includes
#include <ddrShortcut.h>
#include <resCoordOverrideContainer.h>

// Forward declarations
class resStep;

ddrSHORTCUT_DECL(resCoordOverrideContainer, resCoordOverrideContainerShortcut);
ddrMEMBER_SHORTCUT_DECL(resStep, resCoordOverrideContainer, resCoordOverrideContainerInStepShortcut);

#endif