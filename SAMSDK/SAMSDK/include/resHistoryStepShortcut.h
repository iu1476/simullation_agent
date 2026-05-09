#ifndef resHistoryStepShortcut_h
#define resHistoryStepShortcut_h

// Begin local includes
#include <ddrShortcut.h>

// Forward declarations
class resHistoryStep;
class resStep;

ddrSHORTCUT_DECL(resHistoryStep, resHistoryStepShortcut);
ddrMEMBER_SHORTCUT_DECL(resStep, resHistoryStep, resHistoryStepInStepShortcut);

#endif