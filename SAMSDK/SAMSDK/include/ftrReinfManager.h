/* -*- mode: c++ -*- */
#ifndef ftrReinfManager_h
#define ftrReinfManager_h

// Begin local includes
#include <cowListString.h>
#include <cowListInt.h>
#include <omuBaseVarray.h>
#include <ftrPrimaryObject.h>
// Forward Declarations
//
// Class definition
//

class ftrReinfManager
{

public:

    // Constructor, Destructor
    ftrReinfManager();
    ~ftrReinfManager();

    // Number of skins and stringers
    // po           - in  - accessor primary object
    // numSkins     - out - number of skins
    // numStringers - out - number of stringers
    // instId       - in  - If value is default, will loop over all instances for assembly
    virtual void NumReinforcements(const ftrPrimaryObject *po,
				   uint& numSkins,
				   uint& numStringers,
				   int instId = ftrPrimaryObject::DefaultInstId()) const {}

    // Names of the skins and stringers
    // Arguments:
    // po             - in  - accessor primary object
    // skNames        - out - skin names
    // stNames        - out - stringer names
    // appendInstName - in  - append instance name
    // instId         - in  - If value is default, will loop over all instances for assembly
    virtual void GetReinforcementNames(const ftrPrimaryObject *po,
				       cowListString& skNames,
				       cowListString& stNames,
				       bool appendInstName = false,
				       int instId = ftrPrimaryObject::DefaultInstId()) const {}



    // Names and Ids of the reinforcements
    // po             - in  - accessor primary object
    // skNames        - out - skin names (NOT feature names)
    // skIds          - out - skin ids in same order as names (ids to be used on part feature list)
    // stNames        - out - stringer names (NOT feature names)
    // stIds          - out - stringer ids in same order as names (ids to be used on part feature list)
    // appendInstName - in  - append instance name
    // instId         - in  - If value is default, will loop over all instances for assembly
    virtual void GetReinforcementNamesAndIds(const ftrPrimaryObject *po,
					     cowListString& skNames,
					     cowListInt& skIds,
					     cowListString& stNames,
					     cowListInt& stIds,
					     bool appendInstName = false,
					     int instId = ftrPrimaryObject::DefaultInstId())const {}


    // Names and Ids of the reinforcements
    // po             - in  - accessor primary object
    // skNames        - out - skin names (NOT feature names)
    // skIds          - out - skin ids in same order as names (ids to be used on part feature list)
    // skInstIds      - out - Instance ids corresponding to the ith skin
    // stNames        - out - stringer names (NOT feature names)
    // stIds          - out - stringer ids in same order as names (ids to be used on part feature list)
    // stInstIds      - out - Instance ids corresponding to the ith stringer
    // appendInstName - in  - append instance name
    // instId         - in  - If value is default, will loop over all instances for assembly
    virtual void GetReinforcementNamesAndIds(const ftrPrimaryObject *po,
					     cowListString& skNames,
					     cowListInt& skIds,
					     cowListInt& skInstIds,
					     cowListString& stNames,
					     cowListInt& stIds,
					     bool appendInstName = false,
					     int instId = ftrPrimaryObject::DefaultInstId())const {}

    // Geometric components on which reinforcements exists
    // po        - in  - accessor primary object
    // skins     - out - gml_GeometricComponents on which skins exist
    // stringers - out - gml_GeometricComponents on which stringers exist
    // instId    - in  - If value is default, will loop over all instances for assembly
    virtual void GetReinforcementComps(const ftrPrimaryObject *po,
				       omuBaseVarray *skins,
				       omuBaseVarray *stringers,
				       int instId = ftrPrimaryObject::DefaultInstId()) const {}

    // Geometric components on which reinforcements exists
    // po        - in  - accessor primary object
    // setId     - in  - skin / stringer id ( part level id )
    // gcs       - out - gml_GeometricComponents of this skin or stringer id
    // instId    - in  - If value is default, will loop over all instances for assembly
    virtual void GetReinforcementComps(const ftrPrimaryObject *po,
				       int setId,
				       omuBaseVarray *gcs,
				       int instId = ftrPrimaryObject::DefaultInstId()) const {}
};

#endif  // #ifdef ftr_ReinfManager_h


