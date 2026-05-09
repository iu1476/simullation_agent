#ifndef akwModelInfo_h
#define akwModelInfo_h
// Description: Class containing required model data

// Begin local includes
#include <akwModel.h>
#include <akwLayup2SecPtMap.h>
#include <cowListString.h>
#include <cowList.h>
#include <kprCTypeUtils.h>
#include <utlBtreeInt2Ptr.h>
#include <utlBtreeInt2String.h>

// Forward Declarations
class asoKAssembly;
class QString;
class akwJob;
class dtmCDatumRef;
class ftrFeatureList;

//Enums and Structs for Discrete Fields.
enum akwDFLevelEnum { akw_PART, akw_INSTANCE, akw_ASSEMBLY };

struct akwDiscreteField
{
    akwDiscreteField() : dfName(""), level(akw_PART), tableParameters(),
        partName(""), refCount(0)
    {}
    ~akwDiscreteField() {}

    QString dfName;
    QString partName;
    cowListString instanceNames;
    akwDFLevelEnum level;
    int refCount;
    cowListString tableParameters;

    bool operator == (const akwDiscreteField& rhs) const;
    bool operator != (const akwDiscreteField& rhs) const;
};

COWLIST_ITER_DECL(akwDiscreteField, akwDiscreteFieldsList);


class akwModelInfo
{
public:
    akwModelInfo();
    virtual ~akwModelInfo();
    virtual const asoKAssembly* Assy() const = 0;
    virtual const akwJob& Job() const = 0;
    virtual bool V6Format() const = 0;
    virtual bool IsAbaqus() const = 0;
    virtual int AssyElementOffsets(const QString& instName) const = 0;
    virtual int AssyNodeOffsets(const QString& instName) const = 0;
    virtual int GetNewNodeIndex(const QString& instName, bool update = true) = 0;
    virtual int GetNewElementIndex(const QString& instName, bool update = true) = 0;
    virtual QString InstanceName(int pid) const = 0;
    virtual QString GetOrientationName(const dtmCDatumRef&,
        double rotAngle = 0,
        QString eoName = "") const = 0;
    virtual const kprCAnalysisProductEnm AnalysisProduct() const = 0;
    virtual int TeachingNodes() const = 0;
    virtual void DeleteCache();

    virtual bool UseNodeLabels() const { return true; }
    virtual bool UseElemLabels() const { return true; }

    // Methods ( non virtual )
    int AssyNodeOffsetsID(int instId) const;
    int AssyElementOffsetsID(int instId) const;
    const akwModel& Model() const { return model.ConstGet(); }

    // Accessors for cached attachment tables
    //   Note that the client should NOT clean up the attLineData/attPointData
    //   The aif and akw code will take care of it.
    virtual bool AttachmentDataFromInstance(int instId, utlBtreeInt2Ptr*& attLineData, utlBtreeInt2Ptr*& attPointData) const;

    virtual bool VertexSurfacePairsFromInstance(int instId, const ftrFeatureList& flist, const QString& subName, utlBtreeInt2String*& pairData) const;

    // static data members
    static const char* RefPtSuffix();
    static const char* AttachmentPtSuffix();


    // protected:
    akwModelCOW model;

    // To be filled by the various builders.
    akwDiscreteFieldsList discreteFieldsList;

    // Layup section points data
    akwLayup2SecPtMap layupSPMap;
    cowListString coexecutionModels;

protected:
    // Cache tables of attachment lines and points,
    //    (created only as needed)
    // key: instance ID, value = Btree*
    //      Inner Btree key: GC ID
    //      Inner Btree value: prtF_AttLineNodeData* or prtF_AttPtNodeData*
    mutable utlBtreeInt2Ptr instIdToAttachmentLineData;
    mutable utlBtreeInt2Ptr instIdToAttachmentPointData;

    // Cache tables of attachment line endpoints to surface names
    //    (created only as needed)
    // key: instance ID, value = Btree*
    //      Inner Btree key: vertex GC ID
    //      Inner Btree value: surface name string
    mutable utlBtreeInt2Ptr instIdToVertexSurfacePair;
};

#endif /* akwModelInfo_h */