#ifndef resScalarBooleanShortcut_h
#define resScalarBooleanShortcut_h

// Begin local includes
#include <ddrShortcut.h>

// Forward declarations
class resFieldFrame;
class resScalarBool;

ddrSHORTCUT_DECL(resScalarBool, resScalarBooleanShortcut);
ddrSEQUENCE_SHORTCUT_DECL(resFieldFrame, resScalarBool, resScalarBooleanInFieldFrameShortcut);

#endif
