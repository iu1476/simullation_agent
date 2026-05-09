#ifndef resLoadBCDescShortcut_h
#define resLoadBCDescShortcut_h

// Begin local includes
#include <ddrShortcut.h>
#include <resLoadBCDescription.h>

// Forward declarations
template <class A, class B, class C> class clsMap2Obj;
typedef clsMap2Obj<int, resLoadBCDescription, resLoadBCDescriptionCOW> resLoadBCDescriptionContainer;

ddrSHORTCUT_DECL(resLoadBCDescription, resLoadBCDescriptionShortcut);
ddrSEQUENCE_SHORTCUT_DECL(resLoadBCDescriptionContainer, resLoadBCDescription, resLoadBCDescriptionInLoadBCDescriptionContainerShortcut);

#endif