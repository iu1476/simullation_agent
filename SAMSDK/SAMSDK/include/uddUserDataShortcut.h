/* -*- Mode: c++ -*- */
#ifndef uddUserDataShortcut_h
#define uddUserDataShortcut_h

// Begin local includes
#include <ddrShortcut.h>
#include <ddrUserDataContainerFwd.h>

// Forward declarations
class uddUserData;

// Shortcut

ddrSHORTCUT_DECL(uddUserData, uddUserDataShortcut);
ddrDICTIONARY_SHORTCUT_DECL(ddrUserDataContainer, uddUserData, uddUserDataInUserDataContainerShortcut);

#endif