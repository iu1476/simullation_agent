/* -*- mode: c++ -*- */
#ifndef kcoKConstraintShortcut_h
#define kcoKConstraintShortcut_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: kcoKConstraintShortcut.h
//
// Description:  Constraint shortcuts
//

// Includes

// Begin Local Includes

#include <basShortcut.h>
#include <kcoKConstraintContainer.h>

// Forward declarations 

class basNewModel;

// Shortcuts

basSHORTCUT_DECL(kcoCConstraint, kcoKConstraintShortcut);
basDICTIONARY_SHORTCUT_DECL(kcoKConstraintContainer, kcoCConstraint, kcoKConstraintInConstraintContainerShortcut);
basMEMBER_SHORTCUT_DECL(basNewModel, kcoKConstraintContainer, kcoKConstraintContainerInModelShortcut);

#endif  // #ifdef kcoKConstraintShortcut_h