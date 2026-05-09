#ifndef resHistoryShortcut_h
#define resHistoryShortcut_h

// Begin local includes
#include <ddrShortcut.h>
#include <resHistoryContainer.h>

// Forward declarations
class resHistory;

ddrSHORTCUT_DECL(resHistory, resHistoryShortcut);
ddrSEQUENCE_SHORTCUT_DECL(resHistoryContainer, resHistory, resHistoryInHistoryContainerShortcut);

#endif