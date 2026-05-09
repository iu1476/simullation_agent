/* -*- mode: c++ -*- */
#ifndef ftrEvaluatedDatum_h
#define ftrEvaluatedDatum_h

// Begin local includes
#include <ftrEvaluatedData.h>
#include <omuAtom.h>
#include <omuVarrayPtr.h>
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
class gslMatrix;
class gslPoint;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class ftrEvaluatedDatum : public ftrEvaluatedData
{
public:

    ////////////////////////////////////////////////
    ftrEvaluatedDatum(int instId);

    virtual ~ftrEvaluatedDatum();

    virtual omuAtom Type() const;

    virtual omuAtom DisplayType() const;
    virtual ftrEvaluatedData* Copy(const ftrFeatureList&) const = 0;

    /// Delete GM
    virtual void Delete() {};

    virtual void AppendDatum(dtuDatumPoint* datum) = 0;
    virtual void AppendDatum(dtuDatumAxis* datum) = 0;
    virtual void AppendDatum(dtuDatumPlane* datum) = 0;
    virtual void AppendDatum(dtuDatumCsys* datum) = 0;

    virtual dtuDatum* ConstGetDatum(int featId) = 0;

    virtual void DeleteDatum(int featId, bool removeFromIntermediateGMs) = 0;
    virtual void DeleteRefPoint(int featId, bool removeFromIntermediateGMs) = 0;

    virtual gslBBox GetBBox(int suppressed_datums,
        const gslBBox& geom_box) = 0;

    // Datum query
    virtual int NmrDatums() const = 0;

    // Constuct display model
    virtual void AppendDisplayData(gdyDisplayRep* display_rep,
        const ftrFeatureList* flist,
        uint inst_id,
        gslBBox& geom_box,
        const gslMatrix& trans) = 0;

    virtual void GetDatums(uint owner_feat_id,
        int suppressed_datums,
        omuVarrayPtr& datums)const {}; //< Array of dtuDatums

    /// Try to obsolete. Use MakeDatum
    virtual bool ReadDatum(uint feat_id,
        uint owner_feat_id,
        const gslMatrix& trans,
        const gslBBox& geom_box,
        dtuDatum* out)const {
        return true;
    }

    virtual dtuDatum* MakeDatum(uint feat_id,
        uint owner_feat_id,
        const gslMatrix& trans,
        uint axis_id = 0
    ) const 
    {
        return 0;
    }

    // Messaging/database interface

    virtual typTypeTag DynTypeId() const;

    static typTypeTag TypeId();
    ftrEvaluatedDatum* DeepCopy() const
    {
        return (ftrEvaluatedDatum*)(this->ftrEvaluatedData::DeepCopy());
    }


private:
    ////////////////////////////////////////////////
    // Prevent copying and assignment.
    ftrEvaluatedDatum(const ftrEvaluatedDatum&);
    ftrEvaluatedDatum& operator=(const ftrEvaluatedDatum&);


public:

    // Messaging/Database interface
    ftrEvaluatedDatum(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};



#endif  // #ifdef ftrEvaluatedDatum_h