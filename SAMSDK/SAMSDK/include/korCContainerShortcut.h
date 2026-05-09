#ifndef korCContainerShortcut_h
#define korCContainerShortcut_h

// Begin local includes
#include <ddrShortcut.h>
/*to do
#include <korCHistoryContainer.h>
*/
#include <korCFieldContainer.h>

// Forward declarations
class ddrModel;

ddrSHORTCUT_DECL(korCFieldContainer, korCFieldContainerShortcut);
// to do History
//ddrSHORTCUT_DECL(korCHistoryContainer, korCHistoryContainerShortcut);
ddrMEMBER_SHORTCUT_DECL(ddrModel, korCFieldContainer, korCFieldContainerInModelShortcut);
//ddrMEMBER_SHORTCUT_DECL(ddrModel, korCHistoryContainer, korCHistoryContainerInModelShortcut);

#endif
