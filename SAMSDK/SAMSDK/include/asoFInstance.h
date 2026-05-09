/* -*- mode: c++ -*- */
#ifndef asoFInstance_h
#define asoFInstance_h

#include <ftrFeature.h>
#include <bdoTypes.h>
#include <clsxpMapString2String.h>
#include <typTypeTag.h>
#include <gmlGeometricModelVarray.h>
#include <omuPrimEnum.h>
#include <clsUid.h>

#define ASMF_RIGID_BODY_NODE_OFFSET 900000

class gslMatrix;
class ftrFeatureList;
class bmeMesh;

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

enum asoFInstanceType
{
    INSTANCE_FROM_PART,
    INSTANCE_FROM_INSTANCE,
    INSTANCE_FROM_MODEL
};

typedef omuPrimEnum<asoFInstanceType, 1> asoFInstanceTypeConst;

class asoFInstance : public ftrFeature
{
public:
    asoFInstance(ftrFeatureList* fl, const QString& partName, int partId, int modelId, const QString& instName, asoFInstanceType);
    asoFInstance(ftrFeatureList* fl, const QString& partName, int partId, int modelId, const QString& instName, asoFInstanceType, bool lightweight);
    virtual ~asoFInstance(){};

    asoFInstance(const asoFInstance& obj);
    asoFInstance& operator=(const asoFInstance&);

    void SetName( const QString & instName );

    bdoSpace GetSpace() const;
    bdoType GetType() const;
    bdoAnalysis GetAnalysis() const;
    bool HasTwistDof() const;
    // An instance may have an empty GM, eg orphan mesh w ref node.
    // Returns true if the GM has components; Cells/Faces/Edges/Vertices
    bool HasGmComponents() const; 

    void DeleteMesh();

    gmlGeometricModel* GetGM();
    const gmlGeometricModel* ConstGetGM() const;

    void SetLightweight(bool tf);
    bool IsLightweight()const;
    
    asoFInstanceType GetInstanceType() const { return _instanceType; }

    ////////////////////////////////////////////
    // virtuals from ftrFeature.
    ////////////////////////////////////////////
    
    virtual bool EditableInLockedList()const;
    virtual void Resume();                            
    virtual bool Regenerate(ftrFeatureList* fl) = 0;
    virtual bool OK() const;
    virtual bdoId InstFeatId() const;
    virtual QString GetDescription() const;
    virtual QString GetSpecDescription() const = 0;

    virtual void AddToGraph(depGraph&) const;

    virtual ftrFeature *Copy() const = 0;
    virtual FeatureWeight GetWeight() const { return ftr_ZERO; }

    const gslMatrix& GetTransform() const;
    QString GetPartName() const { return _fromInstName;}
    int GetPartId() const {return _fromId; }
    
    void SetPart(const QString& name, int partId);
    
    virtual void UpdateTimeStamps();

    virtual int GetEditedInstance(bool geometry_change) const {return _id;}

    int GetCollectorId()const;

    // get last recorded feature id on part
    int GetLastFeatureIdOnPart(){return _partFeatureId;}
    int ConstGetLastFeatureIdOnPart() const {return _partFeatureId;} 

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();


public:
    ///
    // Adds given external attribute to the map.
    //
    // scAttrName  - Name of the attribute.
    // scAttrValue - Value of the attribute.
    //
    void AddExternalAttribute( const QString & scAttrName,
                               const QString & scAttrValue );

    ///
    // Returns "true" if the attribute already exists, "false" otherwise.
    //
    // scAttrName - Name of the attribute.
    //
    bool HasExternalAttribute( const QString & scAttrName ) const;

    ///
    // Gets the external attribute value for the given attribute name.
    //
    // scAttrName - Name of the attribute.
    //
    QString GetExternalAttribute(const QString & scAttrName) const;

    ///
    // Removes the external attribute with the given name.
    //
    // scAttrName - Name of the attribute.
    //
    void RemoveExternalAttribute(const QString & scAttrName);

public:

    // Messaging/Database interface
    asoFInstance(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

protected:
    void CopyGeom(const ftrFeatureList& fromFL);
    void CopyMesh(const ftrFeatureList& fromFL);
    void CopyOrphanElemAssignments( const bmeMesh*, bmeMesh* );

protected:
    //----------------------------------------------------------------------
    //         Transient Data
    //----------------------------------------------------------------------

    //
    // Last time stamp when the graphics was updated. This is to avoid
    // repeated updating of graphics when the model is out of date and
    // the assembly is locked.
    //
    double m_lastSceneUpdateTimeStamp;//456, 57


protected:
    //----------------------------------------------------------------------
    //         Persistent Data
    //----------------------------------------------------------------------

    QString   _fromInstName;    //464, 58; 472, 59
    int          _fromId; //480, 120
    bool         _ok; //484, 484
    asoFInstanceType _instanceType; // 488, 122
    QString _parentModelName;   // 496, 62; 504, 63
    int _parentModelId;     // 512, 128

    //
    // Timestamp associated with the referenced part at last regeneration.
    //
    double _partTimestamps[TIME_STAMP_COUNT]; // 520, 65; 560, 70

    //
    // Id of last feature on referenced part at last regeneration.
    //
    int _partFeatureId;  // 568, 142

private:
    //----------------------------------------------------------------------
    //         Persistent Data
    //----------------------------------------------------------------------

    //
    // External String attributes.
    //
    clsxpMapString2String   _map_ExtAttr; // 576

    clsUid m_ClsUid;
    clsUid m_TsClsUid;
}; // Class asoF_Instance


// Do not instantiate for abstract class 'asoF_Instance'


#include <ftrAccessor.h>
typedef ftrAccessor<asoFInstance> asoFInstanceAC;
#endif /* asoF_Instance_h */
