#ifndef kinCInteractionShortcut_h
#define kinCInteractionShortcut_h

// Begin local includes
#include <ddrShortcut.h>
#include <kinCInteractionContainer.h>

// Forward declarations
class kinCInteraction;

ddrSHORTCUT_DECL(kinCInteraction, kinCInteractionShortcut);
ddrDICTIONARY_SHORTCUT_DECL(kinCInteractionContainer, kinCInteraction, kinCInteractionInInteractionContainerShortcut);

#endif
