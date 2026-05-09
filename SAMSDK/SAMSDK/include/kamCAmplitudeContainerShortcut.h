#ifndef kamCAmplitudeContainerShortcut_h
#define kamCAmplitudeContainerShortcut_h

// Begin local includes
#include <ddrShortcut.h>
#include <kamCAmplitudeContainer.h>

// Forward declarations
class ddrModel;

ddrSHORTCUT_DECL(kamCAmplitudeContainer, kamCAmplitudeContainerShortcut);
ddrMEMBER_SHORTCUT_DECL(ddrModel, kamCAmplitudeContainer, kamCAmplitudeContainerInModelShortcut);

#endif