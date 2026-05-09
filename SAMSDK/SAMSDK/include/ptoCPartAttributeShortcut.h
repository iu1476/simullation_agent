#ifndef ptoCPartAttributeShortcut_h
#define ptoCPartAttributeShortcut_h

// Begin local includes
#include <ddrShortcut.h>

// Forward declarations
class ptoCPartAttributeList;
class ptoCPartAttribute;

ddrSHORTCUT_DECL(ptoCPartAttribute, ptoCPartAttributeShortcut);
ddrSEQUENCE_SHORTCUT_DECL(ptoCPartAttributeList, ptoCPartAttribute, ptoCPartAttributeInPartAttributeListShortcut);

#endif
