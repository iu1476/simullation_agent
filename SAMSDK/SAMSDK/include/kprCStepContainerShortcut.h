#ifndef kprCStepContainerShortcut_h
#define kprCStepContainerShortcut_h

// Begin local includes
#include <ddrShortcut.h>
#include <kprCStepContainer.h>

// Forward declarations
class ddrModel;

ddrSHORTCUT_DECL(kprCStepContainer, kprCStepContainerShortcut);

ddrMEMBER_SHORTCUT_DECL(ddrModel, kprCStepContainer, kprCStepContainerInModelShortcut);

#endif
