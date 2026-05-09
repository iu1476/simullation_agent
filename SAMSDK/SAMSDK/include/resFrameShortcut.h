#ifndef resFrameShortcut_h
#define resFrameShortcut_h

// Begin local includes
#include <ddrShortcut.h>

// Forward declarations
class resFrame;
template <class V> struct cowVirtual;
typedef cowVirtual<resFrame> CopyFrame;
template <class A, class B> class cowArrayCOW;
typedef cowArrayCOW<resFrame, CopyFrame> resFrameCOW;
template <class Value, class Cow> class clsListObj;
typedef clsListObj<resFrame, resFrameCOW> resFrameContainer;

ddrSHORTCUT_DECL(resFrame, resFrameShortcut);
ddrSEQUENCE_SHORTCUT_DECL(resFrameContainer, resFrame, resFrameInFrameContainerShortcut);

#endif
