#ifndef kseCSectionShortcut_h
#define kseCSectionShortcut_h

// Begin local includes
#include <ddrShortcut.h>

// Forward declarations
class kseCSection;

template <class A> class mdlMapString2ObjCow;
typedef class mdlMapString2ObjCow<kseCSection> kseCSectionContainer;

ddrSHORTCUT_DECL(kseCSection, kseCSectionShortcut);
ddrDICTIONARY_SHORTCUT_DECL(kseCSectionContainer, kseCSection, kseCSectionInSectionContainerShortcut);

#endif