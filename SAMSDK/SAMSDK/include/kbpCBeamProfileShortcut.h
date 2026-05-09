#ifndef kbpCBeamProfileShortcut_h
#define kbpCBeamProfileShortcut_h

// Begin local includes
#include <ddrShortcut.h>
#include <kbpCBeamProfileContainer.h>

// Forward declarations
class kbpCBeamProfile;

ddrSHORTCUT_DECL(kbpCBeamProfile, kbpCBeamProfileShortcut);
ddrDICTIONARY_SHORTCUT_DECL(kbpCBeamProfileContainer, kbpCBeamProfile, kbpCBeamProfileInBeamProfileContainerShortcut);

#endif
