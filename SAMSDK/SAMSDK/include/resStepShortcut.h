/* -*- mode: c++ -*- */
#ifndef resStepShortcut_h
#define resStepShortcut_h

// Begin local includes
#include <ddrShortcut.h>

// Forward declarations
class resStep;
class resStepContainer;

ddrSHORTCUT_DECL(resStep, resStepShortcut);
ddrDICTIONARY_SHORTCUT_DECL(resStepContainer, resStep, resStepInStepContainerShortcut);

#endif