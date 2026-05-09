/* -*- mode: c++ -*- */
#ifndef kefKEngineeringFeatureShortcut_h
#define kefKEngineeringFeatureShortcut_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: kefKEngineeringFeatureShortcut.h
//
// Description:  EngineeringFeature shortcuts
//

// Includes

// Begin Local Includes

#include <basShortcut.h>

// Forward declarations 
class ftrPrimaryObject;
class kefCEngineeringFeatures;

// Shortcuts

basMEMBER_SHORTCUT_DECL(ftrPrimaryObject, kefCEngineeringFeatures, kefKEngineeringFeaturesInPrimObjShortcut);
basSHORTCUT_DECL(kefCEngineeringFeatures,  kefKEngineeringFeaturesShortcut);

#endif  // #ifdef kefKEngineeringFeatureShortcut_h
