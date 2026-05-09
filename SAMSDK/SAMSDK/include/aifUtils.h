/*   -*- mode: c++ -*-   */
#ifndef aifUtils_h
#define aifUtils_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifUtils.h
//
// Description: utility functions in aif code
//

// Includes

// Begin local includes

#include <mdlPropAttributeState.h>
#include <mdlPropagationStatus.h>
#include <QString>

// Forward declarations
class asoKAssembly;
class bmeMesh;
class asoFPartInstance;

// Class definition

class aifUtils
{
public:
    static void SetDeactivateOpFlags(const mdlPropagationStatusEnm& status, bool& deactivate, bool& opEqualsMod);
    static bool CheckDataState(const mdlPropAttributeStateEnm& status, const bool& opEqualsMod);
    static QString GetConnectorSetName(const QString connName);
    static QString GetPointFastenerConnectorSetName(const QString& fastenerName);
    static bool InstanceHasMesh(const asoKAssembly& assy, int instId);
    static bmeMesh* CreateMeshFromFacets(const asoFPartInstance* inst);
    static bool PartHasMesh(const asoFPartInstance& inst, const bool v6Format);

};

#endif // aifUtils_h
