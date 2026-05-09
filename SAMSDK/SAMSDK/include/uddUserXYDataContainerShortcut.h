/* -*- mode: c++ -*- */
#ifndef uddUserXYDataContainerShortcut_h
#define uddUserXYDataContainerShortcut_h

// Begin local includes
#include <ddrShortcut.h>

// Forward declarations

class uddUserData;
class uddUserXYDataContainer;

ddrSHORTCUT_DECL(uddUserXYDataContainer, uddUserXYDataContainerShortcut);
ddrMEMBER_SHORTCUT_DECL(uddUserData, uddUserXYDataContainer, uddUserXYDataContainerInUserDataShortcut);

#endif
