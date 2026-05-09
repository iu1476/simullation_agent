#ifndef resFrameContainerShortcut_h
#define resFrameContainerShortcut_h

// Begin local includes
#include <ddrShortcut.h>
#include <resFrame.h>

// Forward declarations
class QString;
template <class A, class B> class clsListObj;
typedef clsListObj<resFrame, resFrameCOW> resFrameContainer;

class resStep;

ddrSHORTCUT_DECL(resFrameContainer, resFrameContainerShortcut);
ddrMEMBER_SHORTCUT_DECL(resStep, resFrameContainer, resFrameContainerInStepShortcut);

#endif
