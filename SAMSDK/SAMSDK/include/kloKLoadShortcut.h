/* -*- mode: c++ -*- */
#ifndef kloKLoadShortcut_h
#define kloKLoadShortcut_h
// Includes

// Begin Local Includes

#include <basShortcut.h>
#include <kloCLoadContainer.h>

// Forward declarations 

class basNewModel;

// Shortcuts

basSHORTCUT_DECL(kloCLoad, kloKLoadShortcut);
basSHORTCUT_DECL(kloCLoadContainer, kloKLoadContainerShortcut);
basDICTIONARY_SHORTCUT_DECL(kloCLoadContainer, kloCLoad, kloKLoadInLoadContainerShortcut);
basMEMBER_SHORTCUT_DECL(basNewModel, kloCLoadContainer, kloKLoadContainerInModelShortcut);

#endif  // #ifdef kloKLoadShortcut_h
