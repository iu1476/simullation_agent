/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: ptoK_ReinforcementMgr.h
// 
// Description:
//
//    This file contains the definition of the ptoK_ReinforcementMgr class. This is
//    a manager for skins and stringers
//
// Created by: Murali Saminathan
// Date: March 25, 2006

#ifndef ptoKReinforcementMgr_h
#define ptoKReinforcementMgr_h

// Begin local includes
#include <QStringList>
#include <QVector>
//#include <gml_ListComponent.h>
#include <omuArguments.h>
#include <omuVarrayPtr.h>
#include <rftKReinfManager.h>

// Forward Declarations
class ftrPrimaryObject;
class rgnKRegion;
/* todo
class gml_FaceGI;
class gml_CoedgeGI;

class rgnCRegion;
*/
//
// Class definition
//

class ptoKReinforcementMgr : public rftKReinfManager
{

public:

    // Constructor, Destructor
    ptoKReinforcementMgr() {}
    ~ptoKReinforcementMgr() {}

    // Creates a skin reinforcement and returns the region ref
    // args - in  - arguments supplied to create region
    rgnKRegion CreateSkin(ftrPrimaryObject *po,
			   omuArguments& args);

    // Appends the given set id to the reinforcement list
    // *WARNING* Does not create the set
    // po        - in - part
    // setId     - in - set id to append
    // reinfName - in - skin or stringer name
    // isSkin    - in - skin / stringer
 
    
    // Renames the reinforcement name
    //*WARNING* Does not rename the set associated with it.
    // po       - in - part
    // origName - in - old skin / stringer name
    // newName  - in - new skin / stringer name
    void RenameReinforcement(ftrPrimaryObject *po,
			     const QString& origName,
			     const QString& newName,
			     bool isSkin = true);

    // Updates the mesh reinforcements and deletes the mesh on the part
    // po - in - part
    void UpdateMeshForReinforcements(ftrPrimaryObject *po);

    // Number of skins and stringers
    // po           - in  - accessor primary object
    // numSkins     - out - number of skins
    // numStringers - out - number of stringers
    // instId       - in  - inst id (needs to be default inst id)
    virtual void NumReinforcements(const ftrPrimaryObject *po,
				   uint& numSkins,
				   uint& numStringers,
				   int instId = ftrPrimaryObject::DefaultInstId()) const;

    // Number of skins and stringers
    // po           - in  - accessor primary object
    // numSkins     - out - number of skins
    // numStringers - out - number of stringers
    // modelName    - in  - model name (ignored)
    // instId       - in  - inst id (needs to be default inst id)
    virtual void NumReinforcements(const ftrPrimaryObject *po,
				   uint& numSkins,
				   uint& numStringers,
				   QString modelName = QString(),
				   int instId = ftrPrimaryObject::DefaultInstId()) const;

    // Names of the skins and stringers
    // Arguments:
    // po             - in  - accessor primary object
    // skNames        - out - skin names (NOT feature name)
    // stNames        - out - stringer names (NOT feature name)
    // appendInstName - in  - append instance name (ignored)
    // instId         - in  - instance id (needs to be default inst id)
    virtual void GetReinforcementNames(const ftrPrimaryObject *po,
				       QStringList& skNames,
				       QStringList& stNames,
				       bool appendInstName = false,
				       int instId = ftrPrimaryObject::DefaultInstId()) const;

    // Names of the skins and stringers
    // po             - in  - accessor primary object
    // skNames        - out - skin names
    // stNames        - out - stringer names
    // modelName      - in  - model name (ignored)
    // appendInstName - in  - append instance name (ignored)
    // instId         - in  - instance id (needs to be default inst id)
    virtual void GetReinforcementNames(const ftrPrimaryObject *po,
				       QStringList& skNames,
				       QStringList& stNames,
				       QString modelName = QString(),
				       bool appendInstName = false,
				       int instId = ftrPrimaryObject::DefaultInstId()) const;

    // Names and Ids of the reinforcements
    // po             - in  - accessor primary object
    // skNames        - out - skin names (NOT feature name)
    // skIds          - out - skin feature ids in same order as names
    // stNames        - out - stringer names (NOT feature name)
    // stIds          - out - stringer feature ids in same order as names
    // appendInstName - in  - append instance name (ignored)
    // instId         - in  - instance id (needs to be default inst id)
    virtual void GetReinforcementNamesAndIds(const ftrPrimaryObject *po,
					     QStringList& skNames,
					     QVector<int>& skIds,
					     QStringList& stNames,
					     QVector<int>& stIds,
					     bool appendInstName = false,
					     int instId = ftrPrimaryObject::DefaultInstId()) const;


    // Names and Ids of the reinforcements
    // po             - in  - accessor primary object
    // skNames        - out - skin names (NOT feature name)
    // skIds          - out - skin feature ids corresponding to names
    // skInstIds      - out - inst id corresponding to the ith skin - always default ids
    // stNames        - out - stringer names (NOT feature name)
    // stIds          - out - stringer feature ids corresponding to names
    // stInstIds      - out - inst id corresponding to the ith stringer - always default ids
    // appendInstName - in  - append instance name
    // instId         - in  - instance id (needs to be default inst id)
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
    // instId    - in  - instance id (needs to be default inst id)
    virtual void GetReinforcementComps(const ftrPrimaryObject *po,
				       omuBaseVarray *skins,
				       omuBaseVarray *stringers,
				       int instId = ftrPrimaryObject::DefaultInstId()) const;

    // Geometric components on which reinforcements exists
    // po        - in  - accessor primary object
    // setId     - in  - skin / stringer id feature id
    // gcs       - out - gml_GeometricComponents of this skin or stringer id
    // instId    - in  - instance id (needs to be default inst id)
    virtual void GetReinforcementComps(const ftrPrimaryObject *po,
				       int setId,
				       omuBaseVarray *gcs,
				       int instId = ftrPrimaryObject::DefaultInstId()) const;
};

#endif  // #ifdef ptoK_ReinforcementMgr_h


