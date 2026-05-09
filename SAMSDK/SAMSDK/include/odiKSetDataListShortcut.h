#ifndef odiKSetDataListShortcut_h
#define odiKSetDataListShortcut_h

// Begin local includes
#include <rgnCSetDataListShortcut.h>
#include <odiKTypeTable.h>
#include <clsClassRegistrar.h>
#include <clsClassMetadata.h>

// Forward declarations
class odiKAssembly;
class odiKMesh;
class odiKBaseInstance;
class clsReadVisitor;

ddrMEMBER_SHORTCUT_DECL(odiKAssembly, rgnCSetDataList, odiKSetDataListInAssemblyShortcut);
ddrMEMBER_SHORTCUT_DECL(odiKMesh, rgnCSetDataList, odiKSetDataListInMeshShortcut);
ddrMEMBER_SHORTCUT_DECL(odiKBaseInstance, rgnCSetDataList, odiKSetDataListInPartInstanceShortcut);
ddrSEQUENCE_SHORTCUT_DECL(odiKBaseInstance, rgnCSetData, odiKSetDataInPartInstancePartShortcut);

#endif