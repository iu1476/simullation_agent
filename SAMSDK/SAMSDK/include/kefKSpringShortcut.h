/* -*- mode: c++ -*- */
#ifndef kefKSpringShortcut_h
#define kefKSpringShortcut_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: kefK_SpringShortcut.h
//
// Description:  SpringDashpot shortcuts
//

// Includes

// Begin Local Includes

#include <basShortcut.h>
#include <kefCSpringContainer.h>

// Forward declarations
class kefCEngineeringFeatures;

// Shortcuts

basMEMBER_SHORTCUT_DECL(kefCEngineeringFeatures, kefCSpringContainer, kefKSpringContainerInEngFtrShortcut);
basSHORTCUT_DECL(kefCSpring, kefKSpringShortcut);
basDICTIONARY_SHORTCUT_DECL(kefCSpringContainer, kefCSpring, kefKSpringInSpringContainerShortcut);
basMEMBER_SHORTCUT_DECL_ADD(kefCEngineeringFeatures, kefCSpringContainer, 2, kefKAllSpringContainerInEngFtrShortcut);
basMEMBER_SHORTCUT_DECL(basNewModel, kefCSpringContainer, kefKSpringContainerShortcut);

#endif  // #ifdef kefK_SpringShortcut_h