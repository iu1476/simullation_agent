/* -*- mode: c++ -*- */
#ifndef ftrFeature_h
#define ftrFeature_h

//
// Includes
//
#include <assert.h>

// Begin local includes

#include <bdoEOReference.h>
#include <QString>
#include <cowListInt.h>
#include <omuVarrayInt.h>
#include <omuVarrayPtr.h>
#include <omuObjVarray.h>
#include <omuObjTable.h>
#include <omuobjectId.h>    // for omu simpleId
#include <ftrFeatureType.h>
#include <omuAtom.h>
#include <ftrEvaluatedRep.h>
#include <ftrPersId.h>
#include <bdoTypes.h>
#include <cowCOW.h>
#include <ftrConstants.h>
#include <ftrFeatParam.h>
#include <clsxp1DArrayListInt.h>
#include <omuPrimEnum.h>
#include <clsUid.h>
#include <idbUtils.h>
#include <rgnCSetType.h>

#ifdef SAM_FOR_GCH
#include <climits>
#endif
class ftrDatumList;
class ftrEvaluatedData;
//class gdy_Editor;
class ftrFeatureList;
class depGraph;
class gslMatrix;
class omiBlkBitVect;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// Cow for evaluated rep.
COWCOW_DECL(ftrEvaluatedRep);

// ftrFeature modes
enum FeatureMode { MODE_CREATE, MODE_REGEN };

// feature weights
enum FeatureWeight
{
    ftr_ZERO = 0,
    ftr_LOW = 1,
    ftr_MEDIUM = 4,
    ftr_HIGH = 10
};


#define ftr_INVALID INT_MAX
//
// Base class definition
//

class ftrFeature
{
    // To access SetID()
    friend class ftrFeatureList;

public:
    // Constructors, Destructor

    ftrFeature(ftrFeatureList*);

    // Default constructor for restore.
    ftrFeature();                        	         // default

    ftrFeature(const ftrFeature&);

    virtual ~ftrFeature();
    virtual void PreDelete(bool deleteFromIntermediateGMs,
        bool deletingAllFeatures);
    // Copy (used for copying part
    // memory is new'ed and handed over to the client
    virtual ftrFeature* Copy() const;
    virtual void DeleteOrRewireMesh(bool ignoreTimestampsWhenDeletingMesh);

    virtual bool HasFixInSpaceParam(const ftrFeatureList& flist, const depGraph& idGraph) const;

    // Operators 

    ftrFeature& operator=(const ftrFeature&);
    bool operator==(const ftrFeature&) const;
    bool operator!=(const ftrFeature&) const;

    // Member functions

    bool Integrity() const;

    omuSimpleId GetID() const;                       // Get feature ID
    const QString& GetName() const;
    virtual void SetName(const QString& name);

    ftrFeatureType GetFeatureType() const;           // feature type

    virtual void Suppress(bool user_supp = true);       // suppress feature
    bool IsSuppressed() const;                        // is feature suppressed?
    virtual bool IsDetachable() const; // is feature detachable?
    virtual bool IsDisplayable() const; // is feature displayable?

    // allow adding this feature on invalid geometry?
    virtual bool AllowOnInvalidGeometry()const;

    virtual void Resume();                            // resume feature
    bool SysSuppressed() const;                       // is feature suppressed by system?

    void SetFailed(bool);                             // failed on regen
    bool IsFailed() const;                            // has feature failed?
    virtual bool OK() const = 0;

    bool IsUserVisible() const { return _userVisible; }
    void SetUserVisible(bool v) { _userVisible = v; }

    virtual FeatureWeight GetWeight() const;

    bool InCreateMode() const;                        // is feature being created?
    void CancelCreateMode();

    virtual QString GetNoModParamErrString() const; // Error to be displayed
                // if there are no modifiable paramters.

    virtual bdoSpace GetSpace() const;

    virtual bool IsSketchPlacementConstrained()const;

    virtual bool EditableInLockedList() const;

    // Parent features

    void AppendParentID(                              // this feature depends
        int,		                              // on a parent
        bool = true);                                 // pemanently?

    void RemoveParentID(int);                       // this feature depends

    void ClearNonPermanentParents();                  // just keep permanent
                                      // parents

    int NmrParentIDs() const;                       // get number of parents
    int GetNthParentID(                             // get the Nth patent id
        int) const;                                // N

    void GetParentInstIds(cowListInt&) const;

    // Is out of date?
    virtual bool IsOutOfDate() const;
    virtual void SetOutOfDate(bool outofdate = true, bool updateTime = true);

    virtual void UpdateTimeStamps();
    void UpdateTimeStamp(ftrTimeStamp, bool check = false);
    virtual void UpdateInstanceTimeStamp(ftrTimeStamp);
    virtual double GetInstanceTimestamp(ftrTimeStamp) const;

    // GeomData Methods
    void AddGeomData(uint pagenum, ftrEvaluatedData*);
    void GetGeomDataTypes(uint pagenum, omuVarrayInt*) const;
    ftrEvaluatedData* GetGeomDataByType(uint pagenum, omuAtom t);
    bool RemoveGeomDataByType(uint pagenum, omuAtom t,
        ftrEvaluatedData* out = NULL);
    ftrEvaluatedData* GetGeomDataByType(uint pagenum, const char* s);

    // Evaluated Represenatation
    ftrEvaluatedRep& EvaluatedRep();
    const ftrEvaluatedRep& ConstEvaluatedRep() const;

    // Parameter Management
    void AddParam(const QString& name, const QString& dispName,
        double value, int modifiable = 0);
    void AddParam(const QString& name, const QString& dispName,
        int value, int modifiable = 0);
    void AddParam(const QString& name, const QString& dispName,
        bool value, int modifiable = 0);
    void AddParam(const QString& name, const QString& dispName,
        const QString& value, int modifiable = 0);
    void AddParam(const QString& name, const QString& dispName,
        omuPrimEnumBase value, int modifiable = 0);
    const ftrFeatParamVarray& GetParams();
    //void DisplayParams(aio_ostream&);
    const ftrFeatParam* GetParamByName(const QString&) const;
    const ftrFeatParam* GetNthParam(int) const;
    ftrFeatParam* GetParamByName(const QString&);
    ftrFeatParam* GetNthParam(int);
    const ftrFeatParam* GetNthBackupParam(int) const;
    int NmrParams() const;

    // Backup and Restore Mechanisms
    virtual bool Backup(); ///<   return success
    virtual void Restore();

    virtual bool Regenerate(ftrFeatureList*) = 0;    // regenerate

    // to regenerate with a graph
    virtual void AddToGraph(depGraph&) const;

    
    const gslMatrix& GetTransform() const;
    

    // Feature description
    void Info(const ftrFeatureList*);      // Info Details
    virtual QString GetDescription() const;
    virtual QString GetSpecDescription() const;

    virtual void GetFeatureEntities(omuVarrayPtr& primaryHits,
        omuVarrayPtr& secondaryHits)const;


    bdoEOReferenceArray& EOReferences() { return eoRefArray; }
    const bdoEOReferenceArray& EOReferences()const { return eoRefArray; }

    // 0 for vertex, 1 for coedge, 2 for face, 3 for cell
    ftrPersIdMap* GetPersIdMap(int i);
    const ftrPersIdMap* ConstGetPersIdMap(int i) const;
    // once instances of a part have been updated
    void  ClearPersIdMaps();
    //Create a map..
    void CreatePersIdMap(int i);

    /// which GM was modified by this feature
    /// If single instance (GM) , implement this method in derived class
    virtual int GetEditedInstance(bool geometry_change) const;

    /// If multiple instances (GM), implement this method in derived class
    /// If single instance, this method will internally build
    /// a list with single entry using GetEditedInstance above
    virtual void GetEditedInstances(bool geometry_change,
        omiBlkBitVect& instanceIds) const;

    // to be called only for an instance feature
    virtual bool WillRegenerateChangeGeometry()const;

    // used internally by ftrFeatureList to build name-id map
    virtual const QString IdMapSuffix()const;

    // when this feature is created on a part, should the entire part native
    // mesh be deleted automatically, or will the affected region mesh be
    // deleted by the client?
    virtual bool OkToDeletePartMeshOnCreation()const;

    // when this feature is deleted, should the entire part native
    // mesh be deleted automatically, or will the affected region mesh be
    // deleted by the client?
    virtual bool OkToDeletePartMeshOnDeletion()const;

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
    bool IsA(typTypeTag) const;
    ftrFeature* DeepCopy() const 
    {
        return (ftrFeature*)DDBDeepCopyPtr(this, DynTypeId());

    }

    virtual bool RemoveAttachmentsFromGM();
    virtual bool AddSavedAttachmentsToGM();
    virtual const QString& GetRegenerationMessage() const;

    virtual void MinimizeMemory();

    virtual int GetFeatureVersion() const;
    virtual void SetFeatureVersion(int av);

    // Will return something in the form of 17098
    // First 2 digits are ACIS major version
    // Third digit is Service pack #
    // Fourth and Fifth digits are internally used for feature versioning
    static int GetCurrentFeatureVersion();

    // Takes the feature version above and initializes the last 2
    // digits to 00.  So, for 17098 we will return 17000
    static int GetCurrentAcisVersion();

    // The following methods are specific to instances.  But, for access reasons
    // exposed them on ftrFeature

    virtual bool IsLinked(QString& modelName, QString& instanceName) const;
    virtual bool IsLinked() const;
    virtual void SetLinked(const QString& linkedModel, const QString& linkedInstance);
    virtual bool ExcludeFromSimulation() const;
    virtual void SetExcludeFromSimulation(bool tf);

    // The following methods are used for handling regions
    virtual int OwnerFeatureId() const;
    virtual void SetOwnerFeatureId(int featId);

   
    virtual void RegionDeleted(const QString& name,
        rgnCSetTypeBits regionType);
    virtual void RegionRenamed(const QString& oldName,
        const QString& newName,
        rgnCSetTypeBits regionType);

    virtual const ftrFeatureList* GetInstNameFeatList(const QString& modelName,
        QString& name) const;

    // Check and update validity state after regenerate
    bool ValidityChecksAfterRegenerate() const { return _validityChecks; }
    void SetValidityChecksAfterRegenerate(bool vf) { _validityChecks = vf; }


protected:

    void SetFeatureType(ftrFeatureType);

    // data

    omuSimpleId        _id; // 8, 2
    QString             _name; // 16, 2; 24, 3
    int                   _feature_type;          // ftr_FeatureType 32, 8

    FeatureMode	          _mode;	          // Creation or Regen, 36, 9

    bool                 _out_of_date; // 40, 40

    clsxp1DArrayListInt       _parent_ids;            // list of parent ids, 48, 48
    clsxp1DArrayListInt       _is_parent_permanent;   // list of status indicators // 96

    int		 _nmr_params;            // 144, 36 Number of Parameters

    ftrFeatParamVarray params;			// ftrFeature Parameters // 152
    ftrFeatParamVarray bck_params;		// Backup ftrFeature Parameters // 240

    bool                 regenerateFailed; // 328
    bool                 _validityChecks; // 329

    bool                 _userVisible; // 330

    ftrFeatureList* _feat_list; // 336, 42

    QString           _regen_msg;   // 344, 43; 352, 44

    // array of eo's that refer to this feature
    bdoEOReferenceArray eoRefArray; // 360

    // map of parent persId to child persIds created
    // as a result of this feature. One for each type of
    // entity (vertex, coedge, face, cell)
    ftrPersIdMap* _persIdMap[4];  // 408, 51; 416, 52; 424, 53; 432, 54

private:

    int _feat_version; // 440, 110

    static int ftr_CURRENT_FTR_VERSION;

    // Used only by constructors
    void Init();

    void SetID(omuSimpleId);                         // Set feature ID

public:

    // Messaging/Database interface
    ftrFeature(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:
    clsUid m_ClsUid;
};

typedef omuPrimEnum<FeatureMode, 1> ftrFeatureModeConst;

#include <ftrAccessor.h>
typedef ftrAccessor<ftrFeature> ftrFeatureAC;

#endif  // #ifdef ftr_Feature_h

