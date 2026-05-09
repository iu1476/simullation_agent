/* -*- mode: c++ -*- */

#ifndef ftrFeatureList_h
#define ftrFeatureList_h

//
// Includes
//


// Begin local includes
#include <omiIntTableDouble.h>
#include <omuobjectId.h>
#include <omuVarrayInt.h>
#include <omuxoObjTable.h>
#include <omiIntTableInt.h>
#include <bdoTypes.h>
#include <bdoTheory.h>
#include <cowMapUint2Uint.h>
#include <cowListInt.h>
#include <cowListListInt.h>
#include <cowMap.h>
#include <cowCOW.h>
/*todo
#include <gdyReinforcement.h>
*/
#include <ftrConstants.h>
#include <bdoDefaultInstId.h>
#include <omiBlkBitVect.h>
#include <omuVarrayPtr.h>
#include <cowBtreeStringUint.h>
#include <clsUid.h>
#include <clsxoMap.h>
#include <idbUtils.h>

class ftrFeature;
class ftrEvaluatedRep;
class ftrCacheController;
class gslMatrix;
class gslPoint;
class gslBBox;
class g3dPoint;
class depGraph;
class bmeMesh;
class gdyDisplayRep;

class clsWriteVisitor;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

OMUxoOBJTABLE_DECL(ftrFeature, ftrFeatureTable);

typedef cowListListInt ftrSuppressArray;
CLSxoMAP_ITER_DECL(uint, bdoTheory, ftrTheoryTable);
COWCOW_DECL(ftrEvaluatedRep);

enum ftrFeatureListStatus { // filter for status of feature list during regeneration
    ftr_UNKNOWN = 0x1,
    ftr_UP_TO_DATE = 0x2,  // set at end of feature list regeneration
    ftr_EDITING = 0x4,  // regeneration because some feature was edited
    ftr_RESUMING = 0x8,  // regeneration because some features were resumed
    ftr_SUPPRESSING = 0x10, // regeneration because some features were suppressed
    ftr_DELETING = 0x20  // regeneration because some features were deleted
};

//
// Constants
//

#define UPWARD 		0
#define DOWNWARD	1
//
// Class definition
//

class ftrFeatureList
{
public:

    friend class ftrFeature;    // so can use UpdateTimesStamp
    friend class ftrCacheController;
    friend class ftrPrimaryObject;

public:
    ///
    // Constructs ftr_FeatureList object.
    //
    ftrFeatureList();

    ///
    // Copy constructor.
    //
    ftrFeatureList(const ftrFeatureList&);

    ///
    // Destructs ftr_FeatureList object.
    //
    ~ftrFeatureList();

    ///
    // Returns integrity.
    //
    uint Integrity() const;

    ///
    // Returns number of features in the feature list.
    //
    int NmrFeatures() const;

    ///
    // Returns feature identifiers.
    //
    cowListInt GetIds() const;

    ///
    // Populates the given array with feature identifiers.
    //
    // ids - Array to be populated.
    //
    void GetIds(omuVarrayInt& ids) const;

    ///
    // Populates the given block vector with feature identifiers.
    //
    // ids - Block vector to be populated.
    //
    void GetIds(omiBlkBitVect& ids) const;

    ///
    // Returns list of user visible feature identifiers.
    //
    cowListInt GetUserVisibleIds() const;

    ///
    // Returns pointer to the feature with the given feature id.
    //
    // featId - Identifier of the feature.
    //
    ftrFeature* Get(int featId) const;

    ///
    // Returns pointer to the feature with the given feature id.
    //
    // featId - Identifier of the feature.
    //
    const ftrFeature* ConstGet(int featId) const;

    ///
    // Checks if the any feature exists with the given name.
    //
    // featName - Name of the feature.
    //
    bool FeatureExists(const QString& featName) const;

    ///
    // Creates feature name with given prefix and suffix.
    //
    // ftr    - Pointer to the feature.
    // prefix - Prefix to be used for the name.
    // suffix - Suffix to be used for the name.
    //
    QString CreateFeatureName(const ftrFeature* ftr,
        const QString& prefix,
        const QString& suffix = "") const;

    ///
    // Checks if the feature list locked with the given locke type(s).
    //
    // instId   - Id of the instance.
    // lockType - Bitwise OR of different lock types.
    //
    bool IsLocked(int          instId,
        ftrLockType lockType)const;

    ///
    // Checks if given instances are locked.
    //
    // instIds  - Block vector of instance ids.
    // lockType - Bitwise OR of different lock types.
    //
    bool IsLocked(const omiBlkBitVect& instIds,
        ftrLockType           lockType) const;

    ///
    // Locks the instance with the given type lock.
    //
    // instId   - Id of the instance.
    // lockType - Bitwise OR of different lock types.
    //
    bool Lock(int          instId,
        ftrLockType lockType);

    ///
    // Unlocks the given instance.
    //
    // instId   - Id of the instance.
    // lockType - Bitwise OR of different lock types.
    //
    bool UnLock(int          instId,
        ftrLockType lockType);

    ///
    // Returns reference to locked instance map.
    //
    const omiIntTableInt& GetLockedInstanceMap() const
    {
        return _lockedInstanceMap;

    } // GetLockedInstanceMap

    ///
    // Checks if the feature list is out of date.
    //
    bool IsOutOfDate() const;

    ///
    // Returns time stamp value for the given time stamp type.
    //
    // tsType - Time stamp type.
    //
    double GetTimeStamp(ftrTimeStamp tsType = anyTS) const;

    ///
    // Gets instance time stamp.
    //
    // instanceId - Id of the instance.
    // tsType     - Time stamp type.
    //
    double GetInstanceTimestamp(uint          instanceId,
        ftrTimeStamp tsType = anyTS) const;

    ///
    // Checks if the given time stamp is older or not.
    //
    // tsType    - Time stamp type.
    // timeStamp - Type of time stamp.
    //
    bool IsOlder(ftrTimeStamp tsType, double timeStamp) const;

    ///
    // Suppresses feature with given identifier.
    //
    // id        - Identifier of the feature.
    // user_supp - Flag to indicate if the feature is suppressed by the
    //             user or system.
    //
    bool Suppress(int id, bool user_supp = true);

    ///
    // Suppresses features dependent on the given feature in the
    // given direction.
    //
    // id        - Identifier of the feature.
    // ids       - List of suppressed features.
    // direction - Direction of lineage. (Parent/Child).
    //
    void SuppressedLineage(int           id,
        cowListInt& ids,
        int           direction) const;

    ///
    // Resumes the feature with the given identifier.
    //
    // id - Identifier of the feature.
    //
    bool Resume(int id);

    ///
    // Resumes all the features in the given direction.
    //
    // id        - Identifier of the feature.
    // direction - Direction of lineage. (Parent/Child).
    //
    void ResumeRecursive(int id,
        int direction);

    ///
    // Checks if the given feature is detachable.
    //
    // id               - Identifier of the feature.
    // with_descendants - ???
    //
    bool IsDetachable(int  id,
        bool with_descendants = true);

    ///
    // Deletes all the features.
    //
    void DeleteAll();

    /// delete the feature with the given featId
    //
    // id - Id of the feature to be deleted.
    //
    bool Delete(int featId);

    ///
    // Sets the given feature as out of date.
    //
    // id - Id of the feature.
    //
    void SetOutOfDate(int id);

    ///
    // Sets the feature list as out of date.
    //
    void SetOutOfDate()
    {
        _out_of_date = true;

    } // SetOutOfDate

    void AddStatus(ftrFeatureListStatus fs);
    uint GetStatus() const { return _status; }

    ///
    // Checks if there is any displayable features.
    //
    bool HasDisplayableFeatures() const;

    ///
    // Gets the children of the given feature.
    //
    // id       - Id of the feature.
    // childIds - List to be populated with child ids.
    //
    void GetChildrenIDs(int           id,
        cowListInt& childIds) const;

    ///
    // Gets the parents of the given feature.
    //
    // id        - Id of the feature.
    // parentIds - List to be populated with parent ids.
    //
    void GetParentIDs(int           id,
        cowListInt& parentIds) const;

    ///
    // Sets id and appends the given feature to the feature list.
    //
    // ftr - Feature to be appended to the feature list.
    //
    bool SetIDAndAppend(ftrFeature* ftr);

    ///
    // Regenerates needed features.
    //
    // ftr - Pointer fo the features.
    // instsToBeModified - List of instances to be modified.
    //
    bool RegenerateNeeded(const ftrFeature* ftr,
        const cowListInt& instsToBeModified) const;

    ///
    // Regenerates given features.
    //
    // featIds - List of features to be regenerated.
    //
    bool Regenerate(const cowListInt& featIds);

    ///
    // Regenerates the given feature and appends to the feature list if the
    // regeneration is successful.
    //
    // ftr - Feature to be regenerated.
    //
    bool RegenerateFeatureAndAppend(ftrFeature* ftr);

    ///
    // Backup mechanism.
    //
    void Backup();

    ///
    // Restore mechanism.
    //
    void Restore();

    ///
    // Checks if mesh exists on the given instance
    //
    // instId - Id of the instance.
    // 
    bool MeshExists(uint instId) const;

    ///
    // Gets the pointer to the mesh associated with the given instance.
    //
    // instId - Id of the instance.
    //
    const bmeMesh* ConstGetMesh(uint instId) const;

    // Gets the pointer to the mesh associated with the given instance.
    //
    // instId - Id of the instance.
    //
    bmeMesh* GetMesh(uint instId);

    ///
    // Sets the mesh on the given instance.
    //
    // instId - Id of the instance.
    // mesh   - Mesh to be associated with the given instance.
    //
    void SetMesh(uint       instId,
        bmeMesh* mesh);

    ///
    // Deletes the mesh on the given instance.
    //
    // instId - Id of the instance.
    //
    bool DeleteMesh(uint instId);

    ///
    // Returns the evaluated representation associated with the feature list.
    //
    ftrEvaluatedRep& EvaluatedRep();

    ///
    // Returns the evaluated representation associated with the feature list.
    //
    const ftrEvaluatedRep& ConstEvaluatedRep() const;

    ///
    // Returns id assigned to the next feature.
    //
    int NextFeatureID() const;

    ///
    // Gets the feature ids suppressed in last suppress operation.
    //
    // ids - Array to be populated.
    //
    void GetLastSuppIds(omuVarrayInt& ids) const;

    ///
    // Pops up last feature that got suppressed from the stack. 
    //
    void PopLastSuppIds();

    ///
    // Returns number of suppressed features in the last suppress operation.
    //
    uint NumSuppIdGroups() const
    {
        return suppressIds.Length();

    } // NumSuppIdGroups

    ///
    // Gets the bounding box based on the given instances.
    //
    // instances - Block vector containing instance identifiers. If null
    //             full bounding box is returned.
    //

    gslBBox GetGeomBBox(const omiBlkBitVect* instances = 0) const;

    ///
    // Gets the bounding box.
    //
    // suppressed_datums - Bitwise OR of datum types.
    // instances         - Block vector containing instance identifiers. If
    //                     null, full bounding box is returned.
    //

    gslBBox GetBBox(int suppressed_datums = 0, const omiBlkBitVect* instances = 0)const;


    ///
    // Gets the time.
    //
    static double GetTime();

    ///
    // Builds the dependency graph.
    //
    void BuildGraph(depGraph& idGraph) const;

    ///
    // Checks if the given feature has cycle in the dependcy graph.
    //
    // ftr - Feature to be checked.
    //
    bool HasCycle(ftrFeature* ftr) const;

    ///
    // Associates the given theory with given instance.
    //
    // instanceId - Id of the instance.
    // theory     - Theory to be associated.
    //
    void SetTheory(uint instanceId, const bdoTheory& theory);

    ///
    // Gets the theory associated with the given instance.
    //
    // instanceId - Id of the instance.
    //
    bdoTheory GetTheory(uint instanceId) const;

    ///
    // Checks if the given space is contained in the instance list.
    //
    // space           - Space to be tested.
    // instIdsToIgnore - Instance ids to be ignored during checking.
    //
    bool ContainsSpace(bdoSpace space, const omiBlkBitVect& instIdsToIgnore) const;

    ///
    // Checks if there is any corrupted geometry.
    //
    bool HasCorruptedGeometry() const;

    ///
    // Checks if there is any corrupted geometry on the given instance.
    //
    // instId - Id of the instance.
    //
    bool HasCorruptedGeometry(int instId) const;

    ///
    // Sets the granularity.
    //
    // granularity - Granularity value.
    //
    void SetGranularity(int granularity);

    ///
    // Gets the reinforcement table.
    //

    /* todo
    gdy_ReinforcementTable & GetReinforcementTable()
    {
        return reinforcement_table;

    } // GetReinforcementTable

    ///
    // Gets the reinforcement table.
    //
    const gdy_ReinforcementTable& ConstGetReinforcementTable() const
    {
        return reinforcement_table;

    } // ConstGetReinforcementTable
    */
    ///
    // Clear the intermediate states.
    //
    void ClearIntermediateStates();

    ///
    // Store an intermediate state.
    //
    bool StoreIntermediateState(QString& errStr);

    ///
    // Minimize GMs in stored states.
    //
    void MinimizeMemoryInStoredStates() const;

    ///
    // Generate unique identifier for feature.
    //
    int GenerateID();

    ///
    // Gets currently regenerating featuer.
    //
    ftrFeature* GetCurrentlyRegeneratingFeature() const
    {
        return _current_f;

    } // GetCurrentlyRegeneratingFeature

    ///
    // Distributes feature list.
    //
    void DistributeFeatureList();

    ///
    // Updates time stamp.
    //
    // tsType          - Time stamp type.
    // check           - ???
    // debug_feat_name - ???
    //
    void UpdateTimeStamp(ftrTimeStamp tsType,
        bool          check = false,
        const char* debug_feat_name = 0);

    ///
    // Updates instance time stamp.
    //
    // instId - Id of the instance.
    // tsType - Type of time stamp to be updated.
    //
    void UpdateInstanceTimeStamp(int           instId,
        ftrTimeStamp tsType);

    ///
    // Gets the time stamp for the given instance.
    //
    // instId - Id of the instance.
    // tsType - Type of time stamp.
    //
    double GetInstanceTimestamp(int           instId,
        ftrTimeStamp tsType) const;

    ///
    // Updates reinforcement time stamp.
    //
    // NOTE: Will be removed once Reinforcement is included in the
    //       historic community
    void UpdateReinforcementTimeStamp();

    ///
    // Gets the cache controller.
    //
    ftrCacheController* GetCacheController()
    {
        return _cacheController;

    } // GetCacheController

    ///
    //
    // Gets list of feature ids that last modified the geometry of specified
    // instances.
    //
    // instId - Vector of instance ids.
    //
    cowListInt FindLastGeometryFeatures(
        const omiBlkBitVect& instIds);

    ///
    // Checks if mdb is being upgraded.
    //
    bool& IsMdbBeingUpgraded()
    {
        return _mdbUpgraded;

    } // IsMdbBeingUpgraded

    ///
    // Returns reference to the dependency graph.
    //
    depGraph& GetGraph()
    {
        return *idGraph;

    } // GetGraph

    ///
    // Gets the reference to mutated name id map.
    //
    // NOTE: Use for fast access - !!USE WITH CARE!! - note you must use
    //       the mutated name for sets and surfaces.
    //
    const cowBtreeStringUint& GetMutatedNameIdMap() const
    {
        return _name_to_id_map;

    } // GetMutatedNameIdMap

    ///
    // Clears any changes set for regeneation.
    //
    void ClearChanges();

    ///
    // Updates edited features in the dependecy graph.
    //
    void UpdateEditedFeatures();

    ///
    // Resumes all system suppressed features.
    //
    void ResumeAllSysSuppressed();

    ///
    // Gets reference to the vector of edited instances from delete operation.
    //
    inline const omiBlkBitVect& GetEditedInstIdsFromDel() const
    {
        return _editedInstanceIds;

    } // GetEditedInstIdsFromDel

    ///
    // Sets flag to allow feature creation when feature list is locked.
    //
    void AllowFeatureCreationWhenLocked(bool qAllowFtrCreation)
    {
        allowFtrCreationWhenLocked = qAllowFtrCreation;

    } // AllowFeatureCreationWhenLocked

    ///
    // Finds the features to be regenerated. 
    //
    // Resuming features at the end can use the currrent GM (instead of regenetrating
    // the whole feature list). This status is returned by the func.
    //
    // featuresToRegenerate  - To be populated with features ids.
    // instancesToRegenerate - To be populated with affected instance ids.
    // editedNodes - the edited nodes in the dep graph (before resuming sys suppressed)
    bool FindFeaturesToRegenerate(omiBlkBitVect& featuresToRegenerate,
        omiBlkBitVect& instancesToRegenerate,
        const omiBlkBitVect& editedNodes);

public:

    ///
    // Checks if mdb being upgraded.
    //
    bool IsMdbUpgraded() const
    {
        return _mdbUpgraded;

    } // IsMdbUpgraded

    ///
    // Checks if update validity is needed.
    //
    bool IsUpdateValidityNeeded()const
    {
        return _updateValidity;

    } // IsUpdateValidityNeeded

    ///
    // Sets update validity flag.
    //
    // validity - Update validity flag.
    //   If validity is true, it identifies the last current feature and updates validity
    //   If validity is false, all the features that have the validity check defined are reset
    void SetUpdateValidity(bool validity);

    virtual typTypeTag DynTypeId() const;

    static typTypeTag TypeId();

    ftrFeatureList* DeepCopy() const
    {
        return (ftrFeatureList*)DDBDeepCopyPtr(this, DynTypeId());

    } // DeepCopy

    ///
    // DDB interface
    //
    void NewUid();

public:
    // Messaging/Database interface
    static void CowDtor(clsIntCOW*);
    ftrFeatureList(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    ///
    // Marks the given feature as deleted.
    //
    // ftr - Pointer to the feature.
    //
    void MarkDeletedFeature(const ftrFeature* ftr);

    ///
    // Updated mesh time stamps.
    //
    void UpdateMeshTimestamps();

    ///
    // Gets number of features with particular prefix.
    //
    int GetNmrFeaturesByDescription(const QString& description) const;

    ///
    // Remove feature from the feature list.
    // 
    bool Remove(ftrFeature* ftr);

    ///
    // Initializaiton.
    //
    void Init();

    ///
    // Updates suppress table if needed.
    //
    void UpdateSuppressTable(int id);

    ///
    // Assignment operator.
    //
    ftrFeatureList& operator=(const ftrFeatureList&);

private:

    ///
    // Array of features.
    //
    omuVarrayPtr          _featureArray; // 8

    ///
    // Vector of feature ids.
    //
    omiBlkBitVect         _featureIds; // 40

    ///
    // Array of time stamps.
    //
    double 	           _timestamps[TIME_STAMP_COUNT]; 
    ///
    // Map of instance id with its timestamps.
    //
    omiIntTableDouble _instanceTimestamps[TIME_STAMP_COUNT]; 
    // 136, 17; 160, 20; 184, 23; 208, 26; 232, 29; 256, 32

    ///
    // Display time stamp.
    //
    double 	           _display_ts; // 280, 35

    ///
    // Used for feature id generation.
    //
    int                    _feature_id; // 288, 72

    ///
    // Feature id currently being regenerated.
    //
    int                    _current_regen_id; // 292, 73

    ///
    // Feature pointer currently being regenerated.
    //
    ftrFeature* _current_f; // 296, 37 

    ///
    // Out of date flag.
    //
    bool                   _out_of_date; // 304, 304

    ///
    // Filter for current status of feature list
    //
    uint                   _status; // 308, 77

    ///
    // Mdb being upgraded flag.
    //
    bool                   _mdbUpgraded; // 312, 312

    ///
    // Update validity flag.
    //
    bool                   _updateValidity; // 313, 313

    ///
    // Map of instanceId to lock reasons:
    //
    // ftr_UserLock|ftr_DatabaseLock|ftr_LightweightLock
    // |ftr_MaterialStateLock, etc defined in ftr_Constants
    //
    omiIntTableInt        _lockedInstanceMap; // 320

    ///
    // Edited instances due to delete.
    //
    omiBlkBitVect         _editedInstanceIds; // 344

    ///
    // Suppressed feature ids.
    //
    // One entry for each suppress operation.
    //
    ftrSuppressArray      suppressIds; // 392

    ///
    // Table of part theory.
    //
    ftrTheoryTable        theory_table; // 424

    ///
    // Reinforcement table.
    //
    //gdy_ReinforcementTable reinforcement_table; // 456

    ///
    // Evaluate representation.
    //
    ftrEvaluatedRepCOW    evalRep; // 488

    ///
    // Dependency graph.
    //
    depGraph* idGraph; // 504, 63

    ///
    // Cache controller.
    //
    ftrCacheController* _cacheController; // 512, 64

    ///
    // Name to id map.
    //
    // Used for fast access.
    //
    cowBtreeStringUint   _name_to_id_map; // 520

    ///
    // Flag to allow creation of features when feature list is locked.
    //
    bool                   allowFtrCreationWhenLocked; // 536

private:

    clsUid m_ClsUid;
    clsUid m_FeaturesClsUid;
    clsUid m_FeaturesClsUid2;
    clsUid m_TimestampsClsUid;
    clsUid m_InstanceTsSizeClsUid;
    clsUid m_InstanceTsKeysClsUid;
    clsUid m_InstanceTsValsClsUid;
    clsUid m_LockedInstanceKeysClsUid;
    clsUid m_LockedInstanceValsClsUid;

}; // Class ftr_FeatureList


#endif  // #ifdef ftr_FeatureList_h