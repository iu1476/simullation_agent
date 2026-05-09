/* -*- mode: c++ -*- */
#ifndef kprKStepShortcut_h
#define kprKStepShortcut_h

// Includes

// Begin Local Includes

#include <basShortcut.h>
#include <basIdDictionaryShortcut.h>

// Forward declarations

class kprCStep;
class kprCStepContainer;

// Shortcut

basSHORTCUT_DECL(kprCStep, kprKStepShortcut);
basID_DICTIONARY_SHORTCUT_DECL(kprCStepContainer, kprCStep, kprKStepInStepContainerShortcut);

#endif
