/* -*- mode: c++ -*- */
#ifndef kbcKBCShortcut_h
#define kbcKBCShortcut_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: kbcKBCShortcut.h
//
// Description:  Boundary condition shortcuts
//

// Includes

// Begin Local Includes

#include <basShortcut.h>
#include <kbcCBCContainer.h>

// Forward declarations 

class basNewModel;

// Shortcuts
basSHORTCUT_DECL(kbcCBC, kbcKBCShortcut);
basSHORTCUT_DECL(kbcCBCContainer, kbcKBCContainerShortcut);
basDICTIONARY_SHORTCUT_DECL(kbcCBCContainer, kbcCBC, kbcKBCInBCContainerShortcut);
basMEMBER_SHORTCUT_DECL(basNewModel, kbcCBCContainer, kbcKBCContainerInModelShortcut);

#endif  // #ifdef kbcK_BCShortcut_h
