#ifndef odiKRigidBodyShortcut_h
#define odiKRigidBodyShortcut_h

// Begin local includes
#include <ddrShortcut.h>
#include <odiKRigidBodyList.h>
// Forward declarations

ddrSHORTCUT_DECL(odiKRigidBody, odiKRigidBodyShortcut);
ddrSEQUENCE_SHORTCUT_DECL(odiKRigidBodyList, odiKRigidBody, odiKRigidBodyInRigidBodyListShortcut);

#endif