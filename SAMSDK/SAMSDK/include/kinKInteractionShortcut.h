/* -*- mode: c++ -*- */
#ifndef kinKInteractionShortcut_h
#define kinKInteractionShortcut_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: kinKInteractionShortcut.h
//
// Description:  Interaction shortcuts
//

// Includes

// Begin Local Includes

#include <basShortcut.h>
#include <kinCInteractionContainer.h>
#include <kinCIPContainer.h>

// Forward declarations 

class basNewModel;

// Shortcuts

basSHORTCUT_DECL(kinCInteraction, kinKInteractionShortcut);
basSHORTCUT_DECL(kinCInteractionContainer, kinKInteractionContainerShortcut);
basDICTIONARY_SHORTCUT_DECL(kinCInteractionContainer, kinCInteraction, kinKInteractionInInteractionContainerShortcut);
basMEMBER_SHORTCUT_DECL(basNewModel, kinCInteractionContainer, kinKInteractionContainerInModelShortcut);

basMEMBER_SHORTCUT_DECL(basNewModel, kinCIPContainer, kinKIPContainerInModelShortcut);

#endif  // #ifdef kinKInteractionShortcut_h
