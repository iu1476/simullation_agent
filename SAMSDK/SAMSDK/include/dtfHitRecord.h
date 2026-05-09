/* -*- mode: c++ -*- */
#ifndef dtfHitRecord_h
#define dtfHitRecord_h

// Begin local includes
#include <ftrFeatureHitRecord.h>
#include <gruDirectionArrow.h>
#include <gdyTypes.h>
#include <gdyCompositeHit.h>
#include <dtuDatumEnums.h>

// End local includes

class gdyDisplayRep;
class ftrEvaluatedRep;

class dtfHitRecord : public ftrFeatureHitRecord
{
public:
    // Constructor, Destructor
    dtfHitRecord(dtuDatumType t, uint feat_id, uint inst_id);
    dtfHitRecord(dtuDatumType t, uint feat_id, uint inst_id,
        float depth);
    dtfHitRecord(gdyCompositeHitCTX ctx, uint featId, float depth);

    gruDirectionArrow CreateArrow(
        const ftrEvaluatedRep* evalRep,
        const gdyDisplayRep* dispRep,
        bool flip,
        bool tangential = false) const; // for 2D datum axis only

    void SetCsysAxisType(gdyCsysAxisType t) { csysAxisType = t; }
    gdyCsysAxisType GetCsysAxisType()const { return csysAxisType; }

    void SetOrigin(bool tf) { isOrigin = tf; }
    bool IsOrigin()const { return isOrigin; }
    virtual bool IsEqual(const gdyHitRecord& other)const;

    bool operator==(const dtfHitRecord&) const;
    bool operator!=(const dtfHitRecord&) const;

    gdyCompositeHitCTX GetCompositeHitCTX(
        gdyCompositeType = gdy_SingleCompEnm) const;

    gdyCompHitType GetDatumType()const { return datumType; }

private:
    gdyCompHitType GetGdyDatumType(dtuDatumType t);

    gdyCompHitType datumType; // 64, 16
    gdyCsysAxisType csysAxisType; // 68, 17
    bool isOrigin; // 72
};

#endif /* dtfHitRecord_h */