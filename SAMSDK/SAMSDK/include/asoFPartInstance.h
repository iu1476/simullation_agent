/* -*- mode: c++ -*- */
#ifndef asoFPartInstance_h
#define asoFPartInstance_h

//
// Begin local includes
//
#include <asoFInstance.h>
#include <QString>
#include <clsUid.h>
#include <typTypeTag.h>

class ftrFeatureList;
class bmeMesh;
class gmeMeshUndoWrapper;
class ptoKPart;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class asoFPartInstance : public asoFInstance
{
    friend class asoFCollector;
    
public:
    ///
    // Constructs asoF_PartInstance object.
    //
    // fList        - Pointer to the feature list.
    // partName     - Name of the part.
    // partId       - Id of the part.
    // instName     - Name of the instance.
    // partDBLocked - Flag to indicate if the part is database locked.
    // lightWeight  - Flag to indicate if this instance is light weight or not.
    //
    asoFPartInstance(ftrFeatureList* fList, int modelId, const QString & partName, int partId, const QString & instName, bool partDBLocked, bool lightweight );

    ///
    // Destructs the asoF_PartInstance object.
    //
    virtual ~asoFPartInstance();

    ///
    // Copy constructor.
    //
    asoFPartInstance(const asoFPartInstance& obj);

    ///
    // Assignment operator.
    //
    asoFPartInstance& operator=(const asoFPartInstance&);

    ///
    // Regenerate the feature.
    //
    // fList - Pointer to the feature list.
    //
    bool Regenerate( ftrFeatureList * fList );

    ///
    // Gets the description of the feature.
    //
    virtual QString GetDescription() const;

    ///
    // Gets the specific description of the feature.
    //
    virtual QString GetSpecDescription() const;

    ///
    // Makes a copy of the feature.
    //
    virtual ftrFeature* Copy() const;

    ///
    // Checks if the feature is out of date.
    //
    virtual bool IsOutOfDate() const;

    ///
    // Checks if the feature will regenerate because of change in geometry.
    //
    virtual bool WillRegenerateChangeGeometry() const;
    
    ///
    // Checks if the feature is detachable.
    //
    bool IsDetachable() const
    {
        return false;

    } // IsDetachable

    bool GetPartModelInfo(QString&, int&, QString&, int&) const;

    ///
    // Checks if the geometry of the associated part changed based on the
    // geometry time stamp.
    //
    bool hasGeometryChanged() const;

    ///
    // Checks if the granularity of the associated part changed based on the
    // granularity time stamp.
    //
    bool hasGranularityChanged() const;

    ///
    // Checks if the given entities changed based on the time stamps.
    //
    // qGeomChanged   - out - Geometry changed flag.
    // qDatumChanged  - out - Datum changed flag.
    // qSetChanged    - out - Set changed flag.
    // qMeshChanged   - out - Mesh changed flag.
    // qGranulChanged - out - Granularity changed flage.
    //
    void hasChanged( bool & qGeomChanged,
                     bool & qDatumChanged,
                     bool & qSetChanged,
                     bool & qMeshChanged,
                     bool & qGranulChanged ) const;

    uint GetStartNodeLabel() const { return _startNodeLabel; }
    uint GetStartElemLabel() const { return _startElemLabel; }

    ///
    // Synchronizes the stored mesh time stamp with the part time stamp.
    //
    // eTimeStamp - in - Time stamp to be synched.
    //
    void SyncTimeStamp( ftrTimeStamp eTimeStamp );

    ///
    // Checks if there is only granularity change occurred.
    //
    bool IsOnlyGranularityChanged() const;

    ///
    // Synchronizes the last scene update time stamp.
    //
    void SyncSceneUpdateTimeStamp();

    ///
    // Checks if the last scene update time stamp is out of date.
    //
    bool IsSceneUpdateTimeStampOutOfDate() const;

    ///
    // Performs pre-delete.
    //
    // deleteFromIntermediateGMs - Flag to delete entities from intemediate GMs.
    // deleteingAllFeatures      - Flag to indicate that all features are
    //                             getting deleted.
    //
    void PreDelete( bool deleteFromIntermediateGMs,
		    bool deletingAllFeatures );

    ///
    // Suppreses the feature.
    //
    // user_supp - Flag to indicate if the feature is suppressed by the user.
    //
    void Suppress(bool user_supp=true);

    ///
    // Gets the mesh.
    //
    // Mesh management:  
    // This mesh may be a native or orphan mesh
    // BE CAREFUL if you blindly cast to msh_Mesh
    //
    const bmeMesh* ConstGetMesh() const;

    ///
    // Sets the mesh.
    //
    // This will delete old mesh, if any, for this instance.Memory is handed
    // over.
    //
    void SetMesh( bmeMesh * mesh, gmeMeshUndoWrapper *undo=0 );

    ///
    // Deletes or rewires the mesh.
    //
    // ignoreTSWhenDelMesh - Flag to indicate if times stamp is to be ignored
    //                       when deleting the mesh.
    //
    virtual void DeleteOrRewireMesh( bool ignoreTSWhenDelMesh );

    ///
    // Checks if the mesh exists on the instance.
    //
    bool MeshExists() const;

    ///
    // Gets the part associated with the instance.
    //
    // modelName - Name of the model.
    //
    const ptoKPart* ConstGetPart( const QString & modelName = "" )const;

    ///
    // Gets the part associated with the instance.
    //
    // modelName - Name of the model.
    //
    const ptoKPart* GetPart( const QString & modelName = "" );    
    
    ///
    // Checks if there is display body constraints.
    //
    bool IsDisplayInstance() const;

    virtual bool IsLinked(QString& modelName, QString& instanceName) const;
    virtual bool IsLinked() const;
    virtual void SetLinked(const QString& linkedModel, const QString& linkedInstance);
    virtual bool ExcludeFromSimulation() const;
    virtual void SetExcludeFromSimulation(bool tf);

    void SetStartNodeLabel(uint label);
    void SetStartElemLabel(uint label);
    void SetNodeLabelsForGlobalNumbering (bmeMesh *mesh=0, bool setMesh=false);
    void SetElemLabelsForGlobalNumbering (bmeMesh *mesh=0, bool setMesh=false);

    virtual const ftrFeatureList *GetInstNameFeatList(const QString &modelName,
                                                       QString &name) const;

private:
    bool RegeneratePI(ftrFeatureList* flist);

public:
    //---------------------------------------------------------------------
    // Runtime type defintion methods.
    //---------------------------------------------------------------------

    ///
    // Returns dynamic type identifier.
    //
    virtual typTypeTag DynTypeId() const;

    ///
    // Returns the type identifier of the class.
    //
    static typTypeTag TypeId();

public:

    //---------------------------------------------------------------------
    // Database related methods
    //---------------------------------------------------------------------

    ///
    // Constructor used during database read.
    //
    // readVisitor - in - Reference to the read visitor.
    //
    asoFPartInstance(const clsReadVisitor& readVisitor);

    ///
    // Writes the data using the write visitor.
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

private:
    ///
    // Flag to indicate if the part is database locked.
    //
    bool _part_is_database_locked; // 624
    uint _startNodeLabel, _startElemLabel; // 628, 157; 632, 158
	QString _linkedModelName; // 640, 80; 648, 81
	QString _linkedInstanceName; // 656, 82; 664, 83

	bool _excludeFromSimulation; // 672

    ///
    // Class uid.
    //
    clsUid m_ClsUid;

}; // Class asoF_PartInstance


#include <ftrAccessor.h>
typedef ftrAccessor<asoFPartInstance> asoFPartInstanceAC;

#endif /* asoF_PartInstance_h */
