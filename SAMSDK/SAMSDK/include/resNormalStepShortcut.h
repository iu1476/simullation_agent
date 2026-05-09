/* -*- mode: c++ -*- */
#ifndef resNormalStepShortcut_h
#define resNormalStepShortcut_h

// Begin local includes
#include <ddrShortcut.h>

// Forward declarations
class resNormalStep;
class resStep;

ddrSHORTCUT_DECL(resNormalStep, resNormalStepShortcut);
ddrMEMBER_SHORTCUT_DECL(resStep, resNormalStep, resNormalStepInStepShortcut);

#endif