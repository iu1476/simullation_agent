/* -*- mode: c++ -*- */
#ifndef kfdKDiscreteFieldShortcut_h
#define kfdKDiscreteFieldShortcut_h

///////////////////////////////////////////////////////////////////////////////
// Name: kfdKDiscreteFieldShortcut.h

// Includes

// Begin Local Includes
#include <basShortcut.h>
#include <kfdCDiscreteFieldCont.h>
#include <kfdCDiscreteField.h>

// Forward declarations
class basNewModel;

// Shortcuts
basSHORTCUT_DECL(kfdCDiscreteField, kfdKDiscreteFieldShortcut);
basSHORTCUT_DECL(kfdCDiscreteFieldContainer, kfdKDiscreteFieldContainerShortcut);
basDICTIONARY_SHORTCUT_DECL(kfdCDiscreteFieldContainer, kfdCDiscreteField, kfdKDiscreteFieldInDiscreteFieldContainerShortcut);
basMEMBER_SHORTCUT_DECL(basNewModel, kfdCDiscreteFieldContainer, kfdKDiscreteFieldContainerInModelShortcut);

#endif  // #ifdef kfdKDiscreteFieldShortcut_h