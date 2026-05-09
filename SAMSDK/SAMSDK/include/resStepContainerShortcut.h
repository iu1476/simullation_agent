/* -*- mode: c++ -*- */
#ifndef resStepContainerShortcut_h
#define resStepContainerShortcut_h

// Begin local includes
#include <ddrShortcut.h>

// Forward declarations

class resResult;
class resStepContainer;

ddrSHORTCUT_DECL(resStepContainer, resStepContainerShortcut);
ddrMEMBER_SHORTCUT_DECL(resResult, resStepContainer, resStepContainerInResultShortcut);

#endif