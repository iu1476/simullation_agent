/* -*- mode: c++ -*- */
#ifndef kpfKFieldShortcut_h
#define kpfKFieldShortcut_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: kpfKFieldShortcut.h
//
// Description:  Field shortcuts
//

// Includes

// Begin Local Includes

#include <basShortcut.h>
#include <kpfCFieldContainer.h>

// Forward declarations 

class basNewModel;

// Shortcuts

basSHORTCUT_DECL(kpfCField, kpfKFieldShortcut);
basSHORTCUT_DECL(kpfCFieldContainer, kpfKFieldContainerShortcut);
basDICTIONARY_SHORTCUT_DECL(kpfCFieldContainer, kpfCField, kpfKFieldInFieldContainerShortcut);
basMEMBER_SHORTCUT_DECL(basNewModel, kpfCFieldContainer, kpfKFieldContainerInModelShortcut);

#endif  // #ifdef kpfKFieldShortcut_h
