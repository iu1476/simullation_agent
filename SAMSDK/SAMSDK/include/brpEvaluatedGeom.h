/* -*- mode: c++ -*- */
#ifndef brpEvaluatedGeom_h
#define brpEvaluatedGeom_h

// Begin local includes


#include <bdoTheory.h>
#include <bdoTypes.h>
#include <brpHitRecord.h>
#include <ftrEvaluatedData.h>
#include <gmlGMAdo.h>
#include <gmlGeometricModelVarray.h>
#include <gmlICell.h>
#include <gmlICoedge.h>
#include <gmlIFace.h>
#include <gmlIVertex.h>
#include <omuAtom.h>
#include <omuTableInt.h>
#include <omuVarrayInt.h>
#include <omuVarrayPtr.h>
#include <omiBlkBitVect.h>
#include <typTypeTag.h>
#include <clsUid.h>

class dtuDatum;
class dtuDatumAxis;
class dtuDatumCsys;
class dtuDatumPlane;
class dtuDatumPoint;
class ftrFeatureList;
class gdyDisplayData;
class gdyDisplayRep;
class geuCellDescriptor;
class geuCurvDescriptor;
class geuDotDescriptor;
class geuEdgeDescriptor;
class geuFaceDescriptor;
class geuSurfDescriptor;
class geuVtxDescriptor;
class gmlGeometricModel;
class gmlIntermediateStates;
class gslMatrix;
class gslPoint;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class brpEvaluatedGeom : public ftrEvaluatedData
{
public:

    ////////////////////////////////////////////////
    brpEvaluatedGeom(uint instId, gmlGeometricModel&);

    brpEvaluatedGeom(uint instId);

    virtual ~brpEvaluatedGeom();

    virtual ftrEvaluatedData* Copy(const ftrFeatureList&) const;

    brpEvaluatedGeom* Copy(bool lightweight, uint newFeatId)const;

    /// Recreate gm from ACIS body
    void Recreate();

    /// Rewire fter Copy
    void Rewire();

    void SetTheoryOnGMs(const bdoTheory& theory);

    /// Set display granularity
    void SetGranularity(int granularity);

    /// set feature as context during feature creation
    bool SetContext(int featId);

    /// restore gm from cache
    bool RestoreFromCache(cowListInt& toRegen, cowListInt& regenerated);

    void ResetToLastStoredState(int earliestOutOfDateFeatureId);
    void AddIntermediateState(int featureId);
    void ClearIntermediateStates();
    void DeleteState(int stateId);
    bool StateExists(int stateId)const;
    void MinimizeMemoryInStoredStates() const;

    virtual void ClearTransientGeometryData();
    virtual void ComputeTransientGeometryData();

    bool Integrity() const;

    bool HasCorruptedGeometry() const;

    omuAtom Type() const { return omuAtom("brpEvaluatedGeom"); }

    omuAtom DisplayType() const { return omuAtom("brpDisplayGeom"); }; // type of display object

    /// obsolete: use Get
    gmlGeometricModel* GetGM(uint pid = 1); // unused argument

    const gmlGeometricModel* ConstGetGM() const;

    /// Set, optionally create persistent ids on GM
    void Set(gmlGeometricModel* gm,
        ftrFeatureList* fl,
        bool createPersId = true);

    /// obsolete, use Set (12 uses)
    void ReplaceGM(gmlGeometricModel* gm,
        ftrFeatureList* fl,
        bool createPersId = true);

    /// Delete GM
    void Delete();

    /// remove all the set attributes corresponding to given set id
    void DeleteSetAttributes(int setId, bool deleteFromIntermediateGMs);

    /// When creating an instance, move set and other attributes
    /// from part to instance
    void PushFeatureIds(uint instanceId);

    gslBBox GetBBox(int suppressed_datums, const gslBBox& geom_box);

    /// Constuct display model
    virtual void AppendDisplayData(gdyDisplayRep* display_rep,
        const ftrFeatureList* flist,
        uint inst_id,
        gslBBox& geom_box,
        const gslMatrix& trans);

    virtual void UpdateDisplayData(gdyDisplayRep* display_rep,
        const ftrFeatureList* flist,
        uint inst_id
    );

    /// Get geometric component from Descriptor

    gmlIFace FindEntity(geuSurfDescriptor*);

    bool IsOnCurrentBody(void* ep, int inst_id);

    virtual bool HasGeometry(bool include_refpoints)const;
    gmlIntermediateStates* GetIntermediateGMs() { return _intermediateGms; }

    bool IsGMOwner() { return _gmOwner; }
    void SetIsGMOwner(bool tf) { _gmOwner = tf; }

    bool GMExists() const { return _gmExists; }

    gmlGMAdo& GMAdo() { return _gmAdo; }

    bool IsGeomLoaded() const;

    virtual void ClearTransientMeshData();

    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

    virtual bool SetCurrentAcisVersion(int acis_version);
    virtual void ResetCurrentAcisVersion();
    virtual int GetCurrentAcisVersion() const;
    virtual void UpdateValidityOnGM();
    virtual void GenerateFacetsOnGM();

    ////////////////////////////////////////////////


private:
    gmlGMAdo _gmAdo; // 32
    bool _gmExists; /// 72 to find if _gmAdo points to a valid gm

    bool _gmOwner; /// < 73 does this class 'own' the gm?

    bool built_vtp; // 88

    gmlIntermediateStates* _intermediateGms; // 80, 10


    ////////////////////////////////////////////////
    // Prevent copying and assignment.
    brpEvaluatedGeom(const brpEvaluatedGeom&);
    brpEvaluatedGeom& operator=(const brpEvaluatedGeom&);

public:

    // Messaging/Database interface
    brpEvaluatedGeom(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

#endif  // #ifdef brpEvaluatedGeom_h