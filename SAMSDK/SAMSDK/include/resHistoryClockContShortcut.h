#ifndef resHistoryClockContShortcut_h
#define resHistoryClockContShortcut_h

// Begin local includes
#include <ddrShortcut.h>

#include <resHistoryClockContainer.h>
#include <resHistoryStep.h>

ddrSHORTCUT_DECL(resHistoryClockContainer, resHistoryClockContainerShortcut);
ddrMEMBER_SHORTCUT_DECL(resHistoryStep, resHistoryClockContainer, resHistoryClockContainerInHistoryStepShortcut);

#endif
