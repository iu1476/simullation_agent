#ifndef resScalarIntegerShortcut_h
#define resScalarIntegerShortcut_h

// Begin local includes
#include <ddrShortcut.h>

// Forward declarations
template <class A> class resScalar;
typedef resScalar<int> resScalarInt;
class resFieldFrame;

ddrSHORTCUT_DECL(resScalarInt, resScalarIntegerShortcut);
ddrSEQUENCE_SHORTCUT_DECL(resFieldFrame, resScalarInt, resScalarIntegerInFieldFrameShortcut);

#endif