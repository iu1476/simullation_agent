#ifndef odiKRigidBodyListShortcut_h
#define odiKRigidBodyListShortcut_h

// Begin local includes
#include <ddrShortcut.h>
#include <odiKRigidBodyList.h>
// Forward declarations
class odiKAssembly;
class odiKBaseInstance;
class odiKPart;

ddrSHORTCUT_DECL(odiKRigidBodyList, odiKRigidBodyListShortcut);
ddrMEMBER_SHORTCUT_DECL(odiKAssembly, odiKRigidBodyList, odiKRigidBodyListInAssemblyShortcut);
ddrMEMBER_SHORTCUT_DECL(odiKBaseInstance, odiKRigidBodyList, odiKRigidBodyListInPartInstanceShortcut);
ddrMEMBER_SHORTCUT_DECL(odiKPart, odiKRigidBodyList, odiKRigidBodyListInPartShortcut);

#endif