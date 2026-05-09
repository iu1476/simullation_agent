/* -*- mode: c++ -*- */
#ifndef korKOutputShortcut_h
#define korKOutputShortcut_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: korKOutputShortcut.h
//
// Description:  Output shortcuts
//

// Includes

// Begin Local Includes

#include <basShortcut.h>
#include <korCOutput.h>
#include <korCFieldContainer.h>
#include <korCHistoryContainer.h>

// Forward declarations 

class basNewModel;

// Shortcuts

basSHORTCUT_DECL(korCOutput, korKOutputShortcut);

basSHORTCUT_DECL(korCFieldOutput, korKFieldOutputShortcut);
basSHORTCUT_DECL(korCFieldContainer, korKFieldContainerShortcut);
basDICTIONARY_SHORTCUT_DECL(korCFieldContainer, korCFieldOutput, korKFieldOutputInFieldContainerShortcut);
basMEMBER_SHORTCUT_DECL(basNewModel, korCFieldContainer, korKFieldContainerInModelShortcut);

basDICTIONARY_SHORTCUT_DECL(korCFieldContainer, korCOutput, korKOutputInFieldContainerShortcut);
// TODO

basSHORTCUT_DECL(korCHistoryOutput, korKHistoryOutputShortcut);

basSHORTCUT_DECL(korCHistoryContainer, korKHistoryContainerShortcut);
basDICTIONARY_SHORTCUT_DECL(korCHistoryContainer, korCHistoryOutput, korKHistoryOutputInHistoryContainerShortcut);
basMEMBER_SHORTCUT_DECL(basNewModel, korCHistoryContainer, korKHistoryContainerInModelShortcut);

basDICTIONARY_SHORTCUT_DECL(korCHistoryContainer, korCOutput, korKOutputInHistoryContainerShortcut);

#endif  // #ifdef korKOutputShortcut_hwol
