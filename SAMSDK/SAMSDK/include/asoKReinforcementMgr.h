/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: asoK_ReinforcementMgr.h
// 
// Description:
//
//    This file contains the definition of the asoK_ReinforcementMgr class. This is
//    a manager for skins and stringers
//
// Created: 
#ifndef asoKReinforcementMgr_h
#define asoKReinforcementMgr_h

// Begin local includes
#include <QStringList>
#include <QVector>
//#include <gml_ListComponent.h>
#include <omuVarrayPtr.h>
#include <QString>
#include <rftKReinfManager.h>

// Forward Declarations
class ftrPrimaryObject;
class gml_FaceGI;
class gml_CoedgeGI;
//
// Class definition
//

class asoKReinforcementMgr : public rftKReinfManager
{

public:

    // Constructor, Destructor
    asoKReinforcementMgr() {}
    ~asoKReinforcementMgr() {}
    
    // Number of skins and stringers
    // po           - in  - accessor primary object
    // numSkins     - out - number of skins
    // numStringers - out - number of stringers
    // instId       - in  - inst id ( if default, all instances used)
    virtual void NumReinforcements(const ftrPrimaryObject *po,
				   uint& numSkins,
				   uint& numStringers,
				   int instId = ftrPrimaryObject::DefaultInstId()) const;
    
    // Number of skins and stringers
    // po           - in  - accessor primary object
    // numSkins     - out - number of skins
    // numStringers - out - number of stringers
    // modelName    - in  - model name (if empty, sesK_SessionState is used for info)
    // instId       - in  - inst id (if default, all instance ids will be used)
    virtual void NumReinforcements(const ftrPrimaryObject *po,
				   uint& numSkins,
				   uint& numStringers,
				   QString modelName = "",
				   int instId = ftrPrimaryObject::DefaultInstId()) const;

    // Names of the skins and stringers
    // Arguments:
    // po             - in  - accessor primary object
    // skNames        - out - skin names
    // stNames        - out - stringer names
    // appendInstName - in  - append instance name
    // instId         - in  - instance id (if default, all instances used)
    virtual void GetReinforcementNames(const ftrPrimaryObject *po,
				       QStringList& skNames,
				       QStringList& stNames,
				       bool appendInstName = false,
				       int instId = ftrPrimaryObject::DefaultInstId()) const;

    // Names of the skins and stringers
    // po             - in  - accessor primary object
    // skNames        - out - skin names
    // stNames        - out - stringer names
    // modelName      - in  - model name (if model name is empty, sesK_SessionState
    //                      - would be used to get the information)
    // appendInstName - in  - append instance name
    // instId         - in  - If value is default, will loop over all instances for assembly
    virtual void GetReinforcementNames(const ftrPrimaryObject *po,
				       QStringList& skNames,
				       QStringList& stNames,
				       QString modelName = QString(),
				       bool appendInstName = false,
				       int instId = ftrPrimaryObject::DefaultInstId()) const;

    // Names and Ids of the reinforcements
    // po             - in  - accessor primary object
    // skNames        - out - skin names
    // skIds          - out - skin ids in same order as names (ids to be used on part feature list)
    // stNames        - out - stringer names
    // stIds          - out - stringer ids in same order as names (ids to be used on part feature list)
    // appendInstName - in  - append instance name
    // instId         - in  - instance id (if unspecified, all instances used)
    virtual void GetReinforcementNamesAndIds(const ftrPrimaryObject *po,
					     QStringList& skNames,
					     QVector<int>& skIds,
					     QStringList& stNames,
					     QVector<int>& stIds,
					     bool appendInstName = false,
					     int instId = ftrPrimaryObject::DefaultInstId()) const;

    // Names and Ids of the reinforcements
    // po             - in  - accessor primary object
    // skNames        - out - skin names
    // skIds          - out - skin ids in same order as names (ids to be used on part feature list)
    // skInstIds      - out - inst id corresponding to the ith skin 
    // stNames        - out - stringer names
    // stIds          - out - stringer ids in same order as names (ids to be used on part feature list)
    // stInstIds      - out - inst id corresponding to the ith stringer
    // appendInstName - in  - append instance name
    // instId         - in  - If value is default, will loop over all instances for assembly
    virtual void GetReinforcementNamesAndIds(const ftrPrimaryObject *po,
					     QStringList& skNames,
					     QVector<int>& skIds,
					     QVector<int>& skInstIds,
					     QStringList& stNames,
					     QVector<int>& stIds,
					     QVector<int>& stInstIds,
					     bool appendInstName = false,
					     int instId = ftrPrimaryObject::DefaultInstId())const;

    // Geometric components on which reinforcements exists
    // po        - in  - accessor primary object
    // skins     - out - gml_GeometricComponents on which skins exist
    // stringers - out - gml_GeometricComponents on which stringers exist
    // instId    - in  - instance id (if unspecified, all instances used)
    virtual void GetReinforcementComps(const ftrPrimaryObject *po,
				       omuBaseVarray *skins,
				       omuBaseVarray *stringers,
				       int instId = ftrPrimaryObject::DefaultInstId()) const;

    // Geometric components on which reinforcements exists
    // po        - in  - accessor primary object
    // setId     - in  - skin / stringer id ( part level id )
    // gcs       - out - gml_GeometricComponents of this skin or stringer id
    // instId    - in  - instance id (if unspecified, all instances used)
    virtual void GetReinforcementComps(const ftrPrimaryObject *po,
				       int setId,
				       omuBaseVarray *gcs,
				       int instId = ftrPrimaryObject::DefaultInstId()) const;
};

#endif  // #ifdef asoK_ReinforcementMgr_h


