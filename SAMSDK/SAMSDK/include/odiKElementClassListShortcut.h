#ifndef odiKElementClassListShortcut_h
#define odiKElementClassListShortcut_h

// Begin local includes
#include <ddrShortcut.h>
#include <bmeElementClassList.h>

// Forward declarations
class bmeElementData;

ddrSHORTCUT_DECL(bmeElementClassList, odiKElementClassListShortcut);
ddrMEMBER_SHORTCUT_DECL(bmeElementData, bmeElementClassList, odiKElementClassListInElementDataShortcut);

#endif