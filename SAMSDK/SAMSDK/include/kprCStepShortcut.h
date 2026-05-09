#ifndef kprCStepShortcut_h
#define kprCStepShortcut_h

// Begin local includes
#include <ddrShortcut.h>
#include <kprCStepContainer.h>

// Forward declarations
class kprCStep;

ddrSHORTCUT_DECL(kprCStep, kprCStepShortcut);
ddrDICTIONARY_SHORTCUT_DECL(kprCStepContainer, kprCStep, kprCStepInStepContainerShortcut);

#endif
