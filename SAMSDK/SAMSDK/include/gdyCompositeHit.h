/* -*- mode: c++ -*- */
// bmg_CompositeHit.h
#ifndef gdyCompositeHit_h
#define gdyCompositeHit_h

// Begin local includes
#include <gdyHitRecord.h>
#include <omiBlkBitVect.h>
#include <QString>


// End local includes

class gdyCompHitTrav;

enum gdyCompositeType 
{
    gdy_ZsortCompEnm,
    gdy_BitVecCompEnm,
    gdy_SingleCompEnm,
    gdy_UnkCompEnm
};

//need to add for all other pickable types as needed
enum gdyCompHitType 
{
    gdy_UnkHitEnm,
    gdy_NodeHitEnm,
    gdy_RefNodeHitEnm,
    gdy_ElementHitEnm,
    gdy_FaceHitEnm,
    gdy_EdgeHitEnm,
    gdy_MeshHitEnm,
    gdy_GeomAllBodiesHitEnm,
    gdy_GeomBodyEnm,
    gdy_GeomCellHitEnm,
    gdy_GeomFaceHitEnm,
    gdy_GeomEdgeHitEnm,
    gdy_GeomVertHitEnm,
    gdy_RefPointHitEnm,
    gdy_DatumPointHitEnm,
    gdy_DatumAxisHitEnm,
    gdy_DatumPlaneHitEnm,
    gdy_DatumCsysHitEnm,
    gdy_IPHitEnm,
    gdy_NodeSetHitEnm,
    gdy_ElemSetHitEnm,
    gdy_MaterialSetHitEnm,
    gdy_SectionSetHitEnm,
    gdy_LayupSetHitEnm,
    gdy_PlySetHitEnm,
    gdy_ElTypeSetHitEnm,
    gdy_InstanceHitEnm,
    gdy_BcHitEnm,
    gdy_ConnectorHitEnm,
    gdy_InteractionHitEnm,
    gdy_LoadHitEnm
};

class gdyCompositeHitCTX
{
public:
    gdyCompositeType             compositeType; // 0
    gdyHitRecType                hitRecType; // 4, 1
    gdyCompHitType               compHitType; //8, 2
    gdySurfType                  surfaceType; // 12, 3
    uint                        instanceId; // 16, 4

    // Special identifiers -- should ideally have a derived class.
    bool                          isReinforcement; // 20, 20
    QString                    reinfName; // 24, 3; 32, 4
    gdyReinfType                 reinfType; // 40, 10
    gdyCsysAxisType              csysAxisType; // 44, 11
    bool                          isCsysOrigin; // 48, 48

    // support virtual topology
    bool isIgnoredGC;       // 49, 49

    gdyCompositeHitCTX(gdyCompositeType comptype,
        gdyHitRecType hitrectype,
        gdyCompHitType hittype,
        gdySurfType    surftype,
        uint inst_id) :
        compositeType(comptype),
        hitRecType(hitrectype),
        compHitType(hittype),
        surfaceType(surftype),
        instanceId(inst_id),
        isReinforcement(false),
        isIgnoredGC(false),
        reinfType(gdy_Reinf_None),
        reinfName(""),
        csysAxisType(gdy_Csys_Axis_Invalid),
        isCsysOrigin(false)
    {}

    gdyCompositeHitCTX() :
        compositeType(gdy_UnkCompEnm),
        hitRecType(gdy_None),
        compHitType(gdy_UnkHitEnm),
        surfaceType(gdy_INVALID_SURF),
        instanceId(0),
        isReinforcement(false),
        isIgnoredGC(false),
        reinfType(gdy_Reinf_None),
        reinfName(""),
        csysAxisType(gdy_Csys_Axis_Invalid),
        isCsysOrigin(false)
    {}

    ~gdyCompositeHitCTX() {}

};

inline bool operator == (const gdyCompositeHitCTX& ctx1, const gdyCompositeHitCTX& ctx2)
{
    return (ctx1.compositeType == ctx2.compositeType &&
        ctx1.hitRecType == ctx2.hitRecType &&
        ctx1.compHitType == ctx2.compHitType &&
        ctx1.surfaceType == ctx2.surfaceType &&
        ctx1.instanceId == ctx2.instanceId &&
        ctx1.isReinforcement == ctx2.isReinforcement &&
        ctx1.isIgnoredGC == ctx2.isIgnoredGC &&
        ctx1.reinfName == ctx2.reinfName &&
        ctx1.reinfType == ctx2.reinfType &&
        ctx1.csysAxisType == ctx2.csysAxisType &&
        ctx1.isCsysOrigin == ctx2.isCsysOrigin);
}


class gdyCompositeHit : public gdyHitRecord 
{
public:

    // Constructor
    gdyCompositeHit(const gdyCompositeHitCTX& hitctx);
    gdyCompositeHit(const gdyCompositeHit& hit);


    virtual ~gdyCompositeHit() {}

    uint InstanceId() const;
    gdyCompositeType CompositeType() const { return hitContext.compositeType; }
    gdyHitRecType  HitRecType() const { return hitContext.hitRecType; }
    gdyCompHitType CompHitType() const { return hitContext.compHitType; }
    gdySurfType    SurfaceType() const { return hitContext.surfaceType; }
    QString EntityName() const;
    const gdyCompositeHitCTX& HitContext() const { return hitContext; }
    gdyCompositeHitCTX& HitContext() { return hitContext; }

    // virtual methods
    virtual gdyCompositeHit* Copy() const = 0;
    virtual void AddHit(int id, float depth, float x = 0, float y = 0, float z = 0) = 0;


    virtual uint HitCount() const = 0;
    virtual gdyCompHitTrav* CreateCompHitTrav() const = 0;

    bool CompareContext(const gdyCompositeHitCTX& ctx,
        bool ignoreSurfType = false) const;

    bool CompareContextIgnoreComposite(const gdyCompositeHitCTX& ctx,
        bool ignoreAttrib = false) const;

    void SetInstanceId(int instId);
    void Print() const;

protected:
    gdyCompositeHitCTX hitContext; // 32, 8
};

#endif /* gdyCompositeHit_h */