#ifndef resHistoryContainerShortcut_h
#define resHistoryContainerShortcut_h

// Begin local includes
#include <ddrShortcut.h>
#include <resHistoryStep.h>
#include <resHistoryContainer.h>

ddrSHORTCUT_DECL(resHistoryContainer, resHistoryContainerShortcut);
ddrMEMBER_SHORTCUT_DECL(resHistoryStep, resHistoryContainer, resHistoryContainerInHistoryStepShortcut);

#endif
