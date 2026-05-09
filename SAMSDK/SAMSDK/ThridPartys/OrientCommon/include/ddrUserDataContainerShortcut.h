/* -*- mode: c++ -*- */
#ifndef ddrUserDataContainerShortcut_h
#define ddrUserDataContainerShortcut_h

// Begin local includes
#include <ddrShortcut.h>
#include <ddrUserData.h>
#include <ddrUserDataContainer.h>

// Forward declarations
class ddrDdb;

ddrSHORTCUT_DECL(ddrUserDataContainer, ddrUserDataContainerShortcut);
ddrMEMBER_SHORTCUT_DECL(ddrDdb, ddrUserDataContainer, ddrUserDataContainerInDdbShortcut);

#endif // #ifndef ddrUserDataContainerShortcut_h