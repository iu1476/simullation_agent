#ifndef kpfCFieldShortcut_h
#define kprCFieldShortcut_h

// Begin local includes
#include <kpfCFieldContainer.h>
#include <ddrShortcut.h>

// Forward declarations
class kpfCField;

ddrSHORTCUT_DECL(kpfCField, kpfCFieldShortcut);
ddrDICTIONARY_SHORTCUT_DECL(kpfCFieldContainer, kpfCField, kpfCFieldInFieldContainerShortcut);

#endif
