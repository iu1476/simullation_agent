#ifndef resScalarFloatShortcut_h
#define resScalarFloatShortcut_h

// Begin local includes
#include <ddrShortcut.h>

// Forward declarations
template <class A> class resScalar;
typedef resScalar<float> resScalarFlt;
class resFieldFrame;

ddrSHORTCUT_DECL(resScalarFlt, resScalarFloatShortcut);
ddrSEQUENCE_SHORTCUT_DECL(resFieldFrame, resScalarFlt, resScalarFloatInFieldFrameShortcut);

#endif