#ifndef kpfCFieldContainerShortcut_h
#define kpfCFieldContainerShortcut_h

// Begin local includes
#include <kpfCFieldContainer.h>
#include <ddrShortcut.h>

// Forward declarations
class ddrModel;

ddrSHORTCUT_DECL(kpfCFieldContainer, kpfCFieldContainerShortcut)
ddrMEMBER_SHORTCUT_DECL(ddrModel, kpfCFieldContainer, kpfCFieldContainerInModelShortcut);
#endif
