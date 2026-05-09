/* -*- mode: c++ -*- */
#ifndef ftrPrimaryObject_h
#define ftrPrimaryObject_h

//
// Begin local includes
//
#include <basExtensionTable.h>
#include <bdoTypes.h>
#include <bdoDefaultInstId.h>
#include <clsUid.h>
#include <clsxpMapString2String.h>
#include <ftrAdoFeatureList.h>
#include <idbUtils.h>
#include <typTypeTag.h>

//
// Forward Declarations
//
class ftrFeatureList;
class basNewModel;
class mdlExtension;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;
class ptoCPartAttributeList;
class ftrReinfManager;

//
// Class definition
//
class ftrPrimaryObject
{
public:

    ///
    // Constructs primary object.
    //
    // type - Type of primary object.
    //
    ftrPrimaryObject(bdoType eType);

    ///
    // Destroys the primary object.
    //
    virtual ~ftrPrimaryObject();

    ///
    // Gets the id of the primary object.
    //
    uint GetId() const
    {
        return id;

    } // GetId

    ///
    // Sets the id of the primar object.
    //
    // iId - in - Id of the primary object.
    //
    // NOTE:
    // The IDs of primary objects are now managed by repository. But 
    // some project code needs this id. 
    //
    void SetId(uint iId)
    {
        id = iId;

    } // SetId

    ///
    // Gets the feature list asscoiated with the primary object.
    //
    ftrFeatureList* GetFeatureList();

    ///
    // Gets feature list associated with the primary object.
    //
    const ftrFeatureList& ConstGetFeatureList() const;

    ///
    // Gets the dabase object feature list.
    //
    const ftrAdoFeatureList& ConstGetAdoFeatureList() const
    {
        return flist;

    } // ConstGetAdoFeatureList

    ///
    // Sets the primary object type.
    //
    // eType - in - Primary object type.
    //
    void SetType(bdoType eType)
    {
        type = eType;

    } // SetType

    ///
    // Returns the typ of the primary object.
    //
    bdoType Type() const
    {
        return type;

    } // Type

    ///
    // Checks if there is twist degree of freedom.
    //

    bool IsPart() const;
    bool IsAssembly() const;
    bool HasTwistDof() const;

    // Pure virtual methods
    ///
    // Regenerates the primary object.
    //
    // model - Model to which the primary object is associated with.
    //
    virtual bool Regenerate(basNewModel& model) = 0;

    ///
    // Processes required stuff for regeneration.
    //
    // featuresToRegenerate  - out - List of features to be regenerated.
    // instancesToRegenerate - out - Vector of instances to be regenerated.
    //
    virtual bool PreRegenerate(cowListInt& featuresToRegenerate, omiBlkBitVect& instancesToRegenerate);

    ///
    // Post regenerate call.
    //
    // model - in - Model to which the primary object is associated with.
    //
    virtual void PostRegenerate(basNewModel& model);

    ///
    // Sets the validity of the primary object.
    //
    // qValid - in - Validity flag.
    //
    virtual void SetValidity(bool qValid) = 0;

    ///
    // Sets the validity of the instance.
    //
    // instId - in - Id of the instance.
    // qValid - in - Validity of flag.
    //
    virtual void SetValidity(int  instId,
        bool qValid) = 0;

    ///
    // Checks if the primary object contains the given space or not.
    //
    // space - in - Space to be tested.
    //
    virtual bool ContainsSpace(bdoSpace space) const;

    ///
    // Update the scene.
    //
    virtual void UpdateScene() = 0;

    ///
    // Returns the owner name.
    //
    virtual QString OwnerName() const = 0;

    ///
    // Gets the original primary object associated with the given instance id.
    //
    // instId    - in - Instance id.
    // modelName - in - Name of the model.
    //
    virtual const ftrPrimaryObject* GetOriginalPrimaryObject(int instId, const QString& modelName) const;

    bool HasOrphanElements() const;
    bool HasNativeElements() const;
    //
    // Checks if the primary object has any geometry.
    //
    // qRefPoints - in - Flag to include reference points in the evaluation.
    //
    bool HasGeometry(bool qRefPoints = true) const;

    ///
    // Checks if the primary object has any orpan mesh associated with it.
    //
    bool HasOrphanMesh() const;

    ///
    // Gets the section assignments.
    //
    virtual const ptoCPartAttributeList& ConstGetSectionAssignments() const = 0;

    //
    // Gets the section assignments.
    //
    virtual ptoCPartAttributeList& GetSectionAssignments() = 0;

    ///
    // Gets the connector orientations.
    //
    virtual const ptoCPartAttributeList& ConstGetConnectorOrientations() const = 0;

    ///
    // Gets the connector orientations.
    //
    virtual ptoCPartAttributeList& GetConnectorOrientations() = 0;

    ///
    // Gets the engineering features.
    //
    mdlExtension& GetEngineeringFeatures();

    ///
    // Gets the engineering features.
    //
    const mdlExtension& ConstGetEngineeringFeatures() const;

    ///
    // Checks if there are any engineering features associated with the
    // primary object.
    //
    bool HasEnggFeatures() const
    {
        return validEnggFtrCtnr;

    } // HasEnggFeatures

    ///
    // Performs deep copy and returns pointer to the new primary object.
    //
    ftrPrimaryObject* DeepCopy() const
    {
        return (ftrPrimaryObject*)DDBDeepCopyPtr(this, DynTypeId());

    } // DeepCopy

    ///
    // Returns the default instance id.
    //
    static uint DefaultInstId()
    {
        return bdoDefaultInstId;

    } // DefaultInstId

    ///
    // Gets the time stamp of given type.
    //
    // ts - in - Type of time stamp.
    //
    double GetTimeStamp(ftrTimeStamp ts = anyTS) const;

    // Gets the reinforcement manager
    virtual ftrReinfManager* ReinforcementMgr() = 0;
    virtual const ftrReinfManager* ConstReinforcementMgr() const = 0;

    virtual bool IsLinked(QString& modelName, QString& partName) const { return false; };
    virtual bool IsLinked() const { return false; }
    virtual void SetLinked(const QString& modelName, const QString& partName) {}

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

    ///
    // Checks if this object is of given type.
    //
    // typeTag - in - Class type.
    //
    bool IsA(typTypeTag typeTag) const;

public:
    ///
    // Adds given external attribute to the map.
    //
    // scAttrName  - in - Name of the attribute.
    // scAttrValue - in - Value of the attribute.
    //
    void AddExternalAttribute(const QString& scAttrName,
        const QString& scAttrValue);

    ///
    // Returns "true" if the attribute already exists, "false" otherwise.
    //
    // scAttrName - in - Name of the attribute.
    //
    bool HasExternalAttribute(const QString& scAttrName) const;

    ///
    // Gets the external attribute value for the given attribute name.
    //
    // scAttrName - in - Name of the attribute.
    //
    QString GetExternalAttribute(const QString& scAttrName) const;

    ///
    // Removes the external attribute with the given name.
    //
    // scAttrName - in - Name of the attribute.
    //
    void RemoveExternalAttribute(const QString& scAttrName);


    clsxpMapString2String GetExternalAttributes() const { return map_ExtAttr; }


public:
    //---------------------------------------------------------------------
    // Database related methods
    //---------------------------------------------------------------------
        ///
    // Constructor used during database read.
    //
    // readVisitor - in - Reference to the read visitor.
    //
    ftrPrimaryObject(const clsReadVisitor& readVisitor);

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

protected:

    ///
    // Database object feature list
    //
    ftrAdoFeatureList flist;

private:

    ///
    // Id of the primary object.
    //
    uint        id;

    ///
    // Type of primary object.
    //
    bdoType      type;

    ///
    // Flag to indicate if there are any valid engineering features.
    //
    bool validEnggFtrCtnr;

    ///
    // Engineering features associated with the primary object.
    //
    basExtensionADO engineeringFeatures;

    ///
    // External String attributes.
    //
    // Key   - QString - Name of the attribute.
    // Value - QString - Value of the attribute.
    //
    clsxpMapString2String  map_ExtAttr;

private:
    ///
    // Unique identifier.
    //
    clsUid m_ClsUid;
}; // Class ftr_PrimaryObject


#endif  // #ifdef ftr_PrimaryObject_h