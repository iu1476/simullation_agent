/* -*- mode: c++ -*- */
#ifndef kprKStepContainerShortcut_h
#define kprKStepContainerShortcut_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: kprK_StepContainerShortcut.h
//
// Description: Step container shortcuts.
//

// Includes

// Begin Local Includes

#include <basShortcut.h>

// Forward declarations 

class basNewModel;
class kprCStepContainer;

// Declarations

basSHORTCUT_DECL(kprCStepContainer, kprKStepContainerShortcut);
basMEMBER_SHORTCUT_DECL(basNewModel, kprCStepContainer, kprKStepContainerInModelShortcut);

#endif  // #ifdef kprK_StepContainerShortcut_h
