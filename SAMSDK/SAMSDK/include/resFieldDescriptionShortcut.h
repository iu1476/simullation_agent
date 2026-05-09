#ifndef resFieldDescriptionShortcut_h
#define resFieldDescriptionShortcut_h

// Begin local includes
#include <ddrShortcut.h>
#include <cowArrayCOW.h>

// Forward declarations
class QString;
class resField;
class resFieldDescription;
template <class Val> struct cowVirtual;
typedef cowVirtual<resFieldDescription> FieldDescCopy;
template <class Value, class Copy> class cowCOW;
typedef cowArrayCOW<resFieldDescription, FieldDescCopy> resFieldDescriptionCOW;
template <class A, class B, class C> class clsMap2Obj;
typedef clsMap2Obj<int, resFieldDescription, resFieldDescriptionCOW> resFieldDescriptionContainer;

ddrSHORTCUT_DECL(resFieldDescription, resFieldDescriptionShortcut);
ddrSEQUENCE_SHORTCUT_DECL(resFieldDescriptionContainer, resFieldDescription, resFieldDescriptionInFieldDescriptionContainerShortcut);
ddrMEMBER_SHORTCUT_DECL(resField, resFieldDescription, resFieldDescriptionInFieldShortcut);

#endif
