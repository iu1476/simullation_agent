/* -*- Mode: c++ -*- */
#ifndef uddCustomDataShortcut_h
#define uddCustomDataShortcut_h

// Begin local includes
#include <ddrShortcut.h>
#include <ddrCustomDataContainerFwd.h>

// Forward declarations
class uddCustomData;

// Shortcut

ddrSHORTCUT_DECL(uddCustomData, uddCustomDataShortcut);
ddrDICTIONARY_SHORTCUT_DECL(ddrCustomDataContainer, uddCustomData, uddCustomDataInCustomDataContainerShortcut);

#endif