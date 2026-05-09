/* -*- mode: c++ -*- */
#ifndef asoKAssembly_h
#define asoKAssembly_h
//
// Includes
//

//
// Begin local includes
//
#include <bdoTypes.h>
#include <cowListInt.h>
#include <cowArrayCOW.h>
#include <clsIntCOW.h>
#include <clsUid.h>
#include <ftrPrimaryObject.h>
#include <ptoCPartAttributeList.h>
#include <typTypeTag.h>
#include <omuTablePtr.h>
#include <asoKReinforcementMgr.h>
//
// Forward declarations
//
class asoFCollector;
class asoFPartInstance;
class basNewModel;

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;
class omiBlkBitVect;
class ptoKPart;
class asoKAssembly;
COWARRAYCOW_DECL(asoKAssembly);

//
// Defines
//
#define asoK_THE_ASSEMBLY_NAME "Assembly"

class asoKAssembly : public ftrPrimaryObject
{
public:
    ///
    // Constructs asoKAssembly object.
    //
    asoKAssembly();

    ///
    // Copy constructor.
    //
    // assy - Assembly object to be copied.
    //
    asoKAssembly(const asoKAssembly& assy);

    ///
    // Destructor.
    //
    ~asoKAssembly();

    ///
    // Creates a copy of this object and returns the pointer to the new
    // object.
    //
    virtual ftrPrimaryObject* Copy() const;

    ///
    // Regenerates the assembly.
    //
    // newModel - Reference to the model associated with the assembly.
    //
    bool Regenerate(basNewModel& newModel);

    ///
    // Rewires the assembly.
    //
    // newModel  - Reference to the model associated with the assembly.
    // modelName - 
    //
    void RewireAssembly(basNewModel& newModel,
        const QString& modelName);

    ///
    // Update assembly scene.
    //
    void UpdateScene();

    ///
    // Checks if the assembly is out of date.
    //
    bool IsOutOfDate() const;

    ///
    // Gets the original part associated with the part instance.
    //
    // partInst  - Part instance.
    // modelName - Name of the model.
    //
    const ptoKPart& GetOriginalPart(const asoFPartInstance* partInst, const QString& modelName = QString()) const;

    ///
    // Gets the original primary object.
    //
    // instId    - Id of the instance.
    // modelName - Name of the model.
    //
    virtual const ftrPrimaryObject* GetOriginalPrimaryObject(int instId, const QString& modelName) const;

    ///
    // Creates an unique instance name based on the part name.
    //
    // partName - Part associated with the instance.
    //
    QString CreateInstanceName(const QString& partName) const;

    ///
    // Checks if it is single space.
    //
    // NOTE: Do all instances have the same space?
    //
    bool SingleSpace()const;

    ///
    // Sets the flag to indicate that all the constraints have to be
    // regenerated together.
    //
    // NOTE: Regenerate all constraints of an instance together, after its
    //       collector, irrespective of their order in the feature list
    //
    void SetRegenerateConstraintsTogether(bool tf);

    ///
    // Gets the regenerate constraints together flag.
    //
    bool GetRegenerateConstraintsTogether() const
    {
        return _regenConstraintsTogether;
    }

    ///
    // Sets the validity flag.
    //
    // qValid - Validity flag.
    //
    virtual void SetValidity(bool qValid);

    ///
    // Sets the validity flag for an instance.
    //
    // instId - Instance identifier.
    // qValid - Validity flag.
    //
    virtual void SetValidity(int  instId,
        bool qValid);

    ///
    // Checks if given instance is valid or not.
    //
    // instId - Instance identifier.
    //
    bool IsValid(int instId) const;

    ///
    // Return all set names including internal sets.
    //
    // modelName    - Name of the model.
    // instSetNames - Instance set names.
    // assSetNames  - Assembly set names.
    //
    void GetAllSetNames(const QString& modelName, QStringList& instSetNames, QStringList& assySetNames) const;

    ///
    // Returns all surface names including internal surfaces.
    //
    // modelName    - Name of the model.
    // instSetNames - Instance set names.
    // assSetNames  - Assembly set names.
    //
    void GetAllSurfNames(const QString& modelName,
        QStringList& instSurfNames,
        QStringList& assySurfNames) const;

    ///
    // Returns the owner name.
    //
    QString OwnerName() const
    {
        return asoK_THE_ASSEMBLY_NAME;

    } // OwnerName

        ///
    // Gets the dynamic type identifier.
    //
    virtual typTypeTag     DynTypeId() const;

    ///
    // Gets the type tag.
    //
    static typTypeTag      TypeId();

    ///
    // PreRegenerate callback for application.
    //
    // featuresToRegenerate  - Features to be regenerated.
    // instancesToRegenerate - Instances to be regenerated.
    //
    // NOTE: Let observers (like mesh) do some work before regenerate.
    //
    virtual bool PreRegenerate(cowListInt& featuresToRegenerate, omiBlkBitVect& instancesToRegenerate);

    ///
    // PostRegenerate callback for application.
    //
    // newModel - Reference to the model.
    //
    // NOTE: Let observers (like mesh) do some work after regenerate.
    //
    virtual void PostRegenerate(basNewModel& newModel);

    ///
    // Gets the section assignments.
    //
    virtual ptoCPartAttributeList& GetSectionAssignments();

    ///
    // Gets the section assignments.
    //
    virtual const ptoCPartAttributeList& ConstGetSectionAssignments() const;

    ///
    // Gets the connector orientations.
    //
    virtual ptoCPartAttributeList& GetConnectorOrientations()
    {
        return m_connectorOrientations;
    }

    ///
    // Gets the connector orientations.
    //
    virtual const ptoCPartAttributeList& ConstGetConnectorOrientations() const
    {
        return m_connectorOrientations;
    }

    ///
    // Locks the assembly.
    //
    bool Lock();

    ///
    // UnLocks the assembly.
    //
    // model - Reference to the model. Needed for regeneration.
    //
    bool UnLock(basNewModel& model);

    ///
    // Checks if the assembly is locked.
    //
    bool IsLocked() const;

    ///
    // Locks the assembly with database lock.
    //
    bool SetDatabaseLock();

    ///
    // Checks if the assembly is database locked.
    //
    bool IsDatabaseLocked() const;

    ///
    // Gets the reinforcement associated with the assembly.
    //
    ftrReinfManager* ReinforcementMgr()
    {
        return &m_reinfManager;

    } // ReinforcementMgr

    ///
    // Gets the reinforcement associated with the assembly.
    //
    const ftrReinfManager* ConstReinforcementMgr() const
    {
        return &m_reinfManager;

    } // ConstReinforcementMgr

    ///
    // Process the granularity changes when the assembly is locked.
    //
    void ProcessGranularityChanges();

    ///
    // Get assembly features which have the passed in
    // features as parents instances
    ///
    void GetFtrsWithParentInstExceptPartitions(ftrFeatureList* iFlist, omiBlkBitVect& iParentFtrIds, omiBlkBitVect& iExcludeFtrIds, omiBlkBitVect& oFeatures);



public:
    //---------------------------------------------------------------------
    // Operator methods.
    //---------------------------------------------------------------------

    ///
    // Assignment operator.
    //
    asoKAssembly& operator=(const asoKAssembly& assy);

    ///
    // Equality operator.
    //
    bool operator==(const asoKAssembly&) const;

    ///
    // Inequality operator.
    //
    bool operator!=(const asoKAssembly&) const;

public:
    //---------------------------------------------------------------------
    // Database related methods
    //---------------------------------------------------------------------

    ///
    // Constructor used during database read.
    //
    // readVisitor - in - Reference to the read visitor.
    //
    asoKAssembly(const clsReadVisitor& readVisitor);

    ///
    // Writes the tracking data using the write visitor.
    //
    // writeVisitor - in - Reference to the write visitor.
    //
    virtual void DBWrite(const clsWriteVisitor& writeVisitor) const;

    ///
    // Initializes the meta data for database operations.
    //
    // classRegistrar - Reference to the class registrar.
    //
    static void InitializeMetadata(clsClassRegistrar& classRegistrar);

    ///
    // Destructor for cow object.
    //
    // pIntCOW - in - Pointer to the COW to be deleted.
    //
    static void CowDtor(clsIntCOW* pIntCOW);

private:
    ///
    // Checks if the mesh can be retained.
    //
    // instancesToRegnerate - Instances to be regenerated.
    // ignoreTSWhenDelMesh  - Ignore time stamps when deleting mesh flag.
    //
    // NOTE:
    // If only instance features are the only out-of-date (edited) features
    // find the reason for regeneration - if the only reason is
    // for example, due to a change in sets, then dont delete the mesh
    //
    void CanMeshesBeRetained(
        const omiBlkBitVect& instancesToRegenerate,
        omiBlkBitVect& ignoreTSWhenDelMesh
    );

    ///
    // Reorders the features for regeneration.
    //
    // featuresToRegnerate - Features to be regenerated.
    // constraintFeats     - List of constraint features that will be
    //                       regenerated.
    //
    void ReorderFeaturesToRegenerate(cowListInt& featuresToRegenerate, cowListInt& constraintFeats);

    ///
    // Updates the descriptors for the light weight instances.
    //
    void UpdateSetsOnLWInstances();

    ///
    // Delete the persistent ids tables created for light weight
    // set processing.
    //
    void DeletePersIds(omuTablePtr* instToPersIdMaps);

    ///
    // Gets the edited instances based on the features to regenerate vector.
    //
    // featsToRegen - Feature regeneration vector.
    // instsToRegen - Instances to be regenerated.
    //
    void GetEditedInstances(const omiBlkBitVect& featsToRegen,
        omiBlkBitVect& instsToRegen) const;

    ///
    // Finds type of change made based on the edited features.
    //
    // featsToRegen - Feature regeneration vector.
    // changeMask   - Change mask containing type of changes.
    //
    void DetermineTypeOfChange(const omiBlkBitVect& featsToRegen,
        omiBlkBitVect& changeMask) const;

    ///
    // Checks if the transform change can trigger geometry change.
    //
    // featsToRegen  - Feature regeneration vector.
    // affectedInsts - List of affected instances by the geometry change.
    //
    // NOTE: This should be called only if there is a transform change.
    //
    void GetAffectedInstsForXFormChange(const omiBlkBitVect& featsToRegen, cowListInt& affectedInsts);
    ///
    // Gets the list of affected instances by geometry change in the
    // given instance.
    //
    // instId        - Instance having geometry change.
    // affectedInsts - List of affected instances by the geometry change.
    //
    void GetAffectedInstsForXFormChange(int instId, cowListInt& affectedInsts);

    ///
    // Checks if the edited features can trigger geometry change.
    //
    // featsToRegen  - Feature regeneration vector.
    // affectedInsts - List of affected instances by the geometry change.
    //
    void GetAffectedInstsForGeomChange(const omiBlkBitVect& featsToRegen, cowListInt& affectedInsts);
    ///
    // Gets the list of affected instances by geometry change in the
    // given instance.
    //
    // depFtrId      - Dependent feature id.
    // srcFtrId      - Source feature id on which the dependent depends on.
    // affectedInsts - List of affected instances by the geometry change.
    //
    void GetAffectedInstsForGeomChange(int           depFtrId,
        int           srcFtrId,
        cowListInt& affectedInsts);
    ///
    // Checks if there is any other instance in the ancestory of the given
    // feature other than the given instance.
    //
    // iInstId  - Instance identifier.
    // flist    - Reference to the feature list.
    // idGraph  - Reference to the dependency graph.
    // iFeatId  - Feature whose ancestory is to be checked for any
    //            other instance.
    //
    bool AnyOtherInstInAncestory(int               iInstId,
        ftrFeatureList& flist,
        depGraph& idGraph,
        int               iFeatId);

    ///
    // Updates the dependency graphs with the edited features.
    //
    // flist - Reference to the feature list.
    //
    void UpdateEditedFeatures(ftrFeatureList& flist) const;

    void UpdateModelAndChildInstances(ftrFeatureList& flist) const;
    ///
    // Process assembly boolean feature for regeneration
    //
    // flist - Reference to the feature list.
    //
    void ProcessAsmBoolFeatForRegen(ftrFeatureList& flist) const;

private:

    ///
    // Flat to indicate if the constraints have to be regenerated together
    //
    bool _regenConstraintsTogether; // 144

    ///
    // Section assignments.
    //
    ptoCPartAttributeList m_sectionAssignments; // 152

    ///
    // Connector orientations.
    //
    ptoCPartAttributeList m_connectorOrientations; // 216

    ///
    // Reinforcement manager.
    //
    asoKReinforcementMgr m_reinfManager; // 280

private:

    clsUid m_ClsUid;

}; // Class asoKAssembly


#endif