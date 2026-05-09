/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: brpRefHitRecord.h
// 
// Description:
//
//    This file contains the definition of the brpRefHitRecord class.
//

#ifndef brpRefHitRecord_h
#define brpRefHitRecord_h

// Begin local includes
#include <ftrFeatureHitRecord.h>
#include <gdyCompositeHit.h>
#include <gslPoint.h>

// End local includes

// Forward Declarations
class gdyDisplayRep;
class ftrEvaluatedRep;
class ftrFeatureList;
class g3dPoint;
class gdyCompositeHit;

class brpRefHitRecord : public ftrFeatureHitRecord
{
public:

    // Constructor
    brpRefHitRecord(gdyCompositeHitCTX ctx, uint featId, float depth);
    brpRefHitRecord(int featId, int instId, float depth = 0.0);

    gdyCompositeHitCTX GetCompositeHitCTX(gdyCompositeType composition_type)const;
    void GetPointsOn(const gdyDisplayRep& dispRep,
        const ftrEvaluatedRep& evalRep,
        double	spacing,
        int minDensity,
        g3dListPoint& points,
        bool getInterior);
    bool ComputePoint(const ftrEvaluatedRep&, gslPoint&) const;
};

#endif /* brpRefHitRecord_h */