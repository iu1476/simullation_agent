#ifndef resFieldContainerShortcut_h
#define resFieldContainerShortcut_h

// Begin local includes
#include <ddrShortcut.h>

#include <resFieldFrame.h>
/* todo
#include <resNormalFrame.h>
*/

// Forward declarations

ddrSHORTCUT_DECL(resFieldContainer, resFieldContainerShortcut);
ddrMEMBER_SHORTCUT_DECL(resFieldFrame, resFieldContainer, resFieldContainerInFieldFrameShortcut);
/*todo
ddrMEMBER_SHORTCUT_DECL(resNormalFrame, resFieldContainer, resFieldContainerInNormalFrameShortcut);
*/
#endif
