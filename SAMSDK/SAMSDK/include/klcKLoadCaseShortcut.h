/* -*- mode: c++ -*- */
#ifndef klcKLoadCaseShortcut_h
#define klcKLoadCaseShortcut_h

//
// Description:  load case shortcuts
//

// Includes

// Begin Local Includes

#include <basShortcut.h>
#include <klcCLoadCaseCont.h>

// Forward declarations 
class kprCStep;

// Shortcuts

basSHORTCUT_DECL(klcCLoadCase, klcKLoadCaseShortcut);
basSHORTCUT_DECL(klcCLoadCaseCont, klcKLoadCaseContShortcut);
basDICTIONARY_SHORTCUT_DECL(klcCLoadCaseCont, klcCLoadCase, klcKLoadCaseInLoadCaseContShortcut);
basMEMBER_SHORTCUT_DECL(kprCStep, klcCLoadCaseCont, klcKLoadCaseContInStepShortcut);

#endif  // #ifdef klcCLoadCaseShortcut_h
