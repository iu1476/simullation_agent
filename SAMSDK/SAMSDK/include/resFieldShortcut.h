#ifndef resFieldShortcut_h
#define resFieldShortcut_h

// Begin local includes
#include <ddrShortcut.h>
#include <resFieldContainer.h>

// Forward declarations
class resField;

ddrSHORTCUT_DECL(resField, resFieldShortcut);
ddrSEQUENCE_SHORTCUT_DECL(resFieldContainer, resField, resFieldInFieldContainerShortcut);

#endif
