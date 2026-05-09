#ifndef odiKSetDataShortcut_h
#define odiKSetDataShortcut_h

// Begin local includes

#include <ddrShortcut.h>

class odiKRigidBody;
class rgnCSetData;

// Shortcut declarations
ddrSHORTCUT_DECL(rgnCSetData, rgnCSetDataShortcut);
ddrMEMBER_SHORTCUT_DECL(odiKRigidBody, rgnCSetData, odiKSetDataInRigidBodyShortcut);

#endif // odiKSetDataShortcut_h