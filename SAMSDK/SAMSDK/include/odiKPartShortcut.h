#ifndef odiKPartShortcut_h
#define odiKPartShortcut_h

// Begin local includes
#include <ddrShortcut.h>
#include <odiKPartContainerFwd.h>

// Forward declarations
class odiKPart;

ddrSHORTCUT_DECL(odiKPart, odiKPartShortcut);
ddrDICTIONARY_SHORTCUT_DECL(odiKPartContainer, odiKPart, odiKPartInPartContainerShortcut);

#endif
