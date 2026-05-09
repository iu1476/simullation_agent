#ifndef odiKElementClassShortcut_h
#define odiKElementClassShortcut_h

// Begin local includes
#include <ddrShortcut.h>
#include <bmeElementClassList.h>

// Forward delcarations

class odiKElementClass;

ddrSHORTCUT_DECL(odiKElementClass, odiKElementClassShortcut);
ddrSEQUENCE_SHORTCUT_DECL(bmeElementClassList, odiKElementClass, odiKElementClassInElementClassListShortcut);

#endif