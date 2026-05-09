/* -*- mode: c++ -*- */
#ifndef brpEvaluatedDatum_h
#define brpEvaluatedDatum_h

// Begin local includes

#include <ftrEvaluatedDatum.h>
#include <omuAtom.h>
#include <typTypeTag.h>
#include <clsUid.h>

class brpEvaluatedGeom;
class dtuDatum;
class dtuDatumAxis;
class dtuDatumCsys;
class dtuDatumPlane;
class dtuDatumPoint;
class ftrFeatureList;
class gdyDisplayData;
class gdyDisplayRep;
class gmlGeometricModel;
class gslMatrix;
class gslPoint;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class brpEvaluatedDatum : public ftrEvaluatedDatum
{
public:

    ////////////////////////////////////////////////
    brpEvaluatedDatum(int instId, brpEvaluatedGeom*);

    virtual ~brpEvaluatedDatum();

    virtual ftrEvaluatedData* Copy(const ftrFeatureList&) const;

    const gmlGeometricModel* ConstGetGM() const;

    void SetEvaluatedGeom(brpEvaluatedGeom* egeom) { _evalGeom = egeom; }

    void AppendDatum(dtuDatumPoint* datum);
    void AppendDatum(dtuDatumAxis* datum);
    void AppendDatum(dtuDatumPlane* datum);
    void AppendDatum(dtuDatumCsys* datum);

    virtual dtuDatum* ConstGetDatum(int featId);

    virtual void DeleteDatum(int featId, bool deleteFromIntermediateGMs);
    virtual void DeleteRefPoint(int featId, bool deleteFromIntermediateGMs);

    gslBBox GetBBox(int suppressed_datums,
        const gslBBox& geom_box);

    // Datum query
    int NmrDatums() const;

    // Constuct display model
    virtual void AppendDisplayData(gdyDisplayRep* display_rep,
        const ftrFeatureList* flist,
        uint inst_id,
        gslBBox& geom_box,
        const gslMatrix& trans);

    virtual void GetDatums(uint owner_feat_id,
        int suppressed_datums,
        omuVarrayPtr& datums)const; //< Array of dtuDatums

    /// Try to obsolete. Use MakeDatum
    virtual bool ReadDatum(uint feat_id,
        uint owner_feat_id,
        const gslMatrix& trans,
        const gslBBox& geom_box,
        dtuDatum* out) const;

    virtual dtuDatum* MakeDatum(uint feat_id,
        uint owner_feat_id,
        const gslMatrix& trans,
        uint axis_id = 0) const;



    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

private:
    brpEvaluatedGeom* _evalGeom; // 40, 5

    dtuDatum* tmpDatum; // 48, 6

    ////////////////////////////////////////////////
    // Prevent copying and assignment.
    brpEvaluatedDatum(const brpEvaluatedDatum&);
    brpEvaluatedDatum& operator=(const brpEvaluatedDatum&);


public:

    // Messaging/Database interface
    brpEvaluatedDatum(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

#endif  // #ifdef brpEvaluatedDatum_h