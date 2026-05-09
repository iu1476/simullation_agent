/* -*- mode: c++ -*- */
#ifndef kfdKFieldShortcut_h
#define kfdKFieldShortcut_h

///////////////////////////////////////////////////////////////////////////////
// Name: kfdKFieldShortcut.h

// Includes

// Begin Local Includes
#include <basShortcut.h>
#include <kfdCAnalyticalFieldCont.h>
#include <kfdCField.h>

// Forward declarations
class basNewModel;

// Shortcuts
basSHORTCUT_DECL(kfdCField, kfdKFieldShortcut);
basSHORTCUT_DECL(kfdCAnalyticalField, kfdKAnalyticalFieldShortcut);
basSHORTCUT_DECL(kfdCAnalyticalFieldContainer, kfdKAnalyticalFieldContainerShortcut);
basDICTIONARY_SHORTCUT_DECL(kfdCAnalyticalFieldContainer, kfdCAnalyticalField, kfdKAnalyticalFieldInAnalyticalFieldContShortcut);
basMEMBER_SHORTCUT_DECL(basNewModel, kfdCAnalyticalFieldContainer, kfdKAnalyticalFieldContainerInModelShortcut);

#endif  // #ifdef kfdKFieldShortcut_h
