#ifndef odiKBaseInstanceShortcut_h
#define odiKBaseInstanceShortcut_h

// Begin local includes
#include <ddrShortcut.h>
#include <odiKInstanceContainerFwd.h>

// Forward declarations
class odiKBaseInstance;

ddrSHORTCUT_DECL(odiKBaseInstance, odiKBaseInstanceShortcut);
ddrDICTIONARY_SHORTCUT_DECL(odiKInstanceContainer, odiKBaseInstance, odiKBaseInstanceInInstanceContainerShortcut);

#endif