#ifndef resFieldDescriptionContainerShortcut_h
#define resFieldDescriptionContainerShortcut_h

// Begin local includes
#include <ddrShortcut.h>
#include <resFieldDescription.h>

// Forward declarations
class resFieldStep;
class resNormalStep;
template <class A, class B, class C> class clsMap2Obj;
typedef clsMap2Obj<int, resFieldDescription, resFieldDescriptionCOW> resFieldDescriptionContainer;

ddrSHORTCUT_DECL(resFieldDescriptionContainer, resFieldDescriptionContainerShortcut);
ddrMEMBER_SHORTCUT_DECL(resFieldStep, resFieldDescriptionContainer, resFieldDescriptionContainerInFieldStepShortcut);
ddrMEMBER_SHORTCUT_DECL(resNormalStep, resFieldDescriptionContainer, resFieldDescriptionContainerInNormalStepShortcut);

#endif