#ifndef resScalarDoubleShortcut_h
#define resScalarDoubleShortcut_h

// Begin local includes
#include <ddrShortcut.h>

// Forward declarations
template <class A> class resScalar;
typedef resScalar<double> resScalarDbl;
class resFieldFrame;

ddrSHORTCUT_DECL(resScalarDbl, resScalarDoubleShortcut);
ddrSEQUENCE_SHORTCUT_DECL(resFieldFrame, resScalarDbl, resScalarDoubleInFieldFrameShortcut);

#endif
