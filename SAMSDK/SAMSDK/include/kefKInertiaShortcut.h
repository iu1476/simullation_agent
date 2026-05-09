/* -*- mode: c++ -*- */
#ifndef kefKInertiaShortcut_h
#define kefKInertiaShortcut_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: kefKInertiaShortcut.h
//
// Description:  Inertia shortcuts
//

// Includes

// Begin Local Includes

#include <basShortcut.h>
#include <kefCInertiaContainer.h>

// Forward declarations 
class kefCEngineeringFeatures;

// Shortcuts

basMEMBER_SHORTCUT_DECL(kefCEngineeringFeatures, kefCInertiaContainer, kefKInertiaContainerInEnggFtrShortcut);
basSHORTCUT_DECL(kefCInertia, kefKInertiaShortcut);
basDICTIONARY_SHORTCUT_DECL(kefCInertiaContainer, kefCInertia, kefKInertiaInInertiaContainerShortcut);


#endif  // #ifdef kefKInertiaShortcut_h
