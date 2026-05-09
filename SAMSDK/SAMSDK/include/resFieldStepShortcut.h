/* -*- mode: c++ -*- */
#ifndef resFieldStepShortcut_h
#define resFieldStepShortcut_h

// Begin local includes
#include <ddrShortcut.h>

// Forward declarations
class resFieldStep;
class resStep;

ddrSHORTCUT_DECL(resFieldStep, resFieldStepShortcut);
ddrMEMBER_SHORTCUT_DECL(resStep, resFieldStep, resFieldStepInStepShortcut);

#endif