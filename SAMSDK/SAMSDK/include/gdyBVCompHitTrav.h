/* -*- mode: c++ -*- */
#ifndef gdyBVCompHitTrav_h
#define gdyBVCompHitTrav_h

// definition for BitVecCompHit traversal
// implementation

// Begin local includes
#include <gdyCompHitTrav.h>
#include <omiBlkBitVectTrav.h>

// End local includes
class gdyBitVecCompHit;

class gdyBVCompHitTrav : public gdyCompHitTrav 
{
public:
    // Constructor
    gdyBVCompHitTrav(const gdyBitVecCompHit* hit);

    ~gdyBVCompHitTrav() {}

    //virtual methods
    bool First(uint& idx);

    bool Last(uint& idx);

    bool Next(uint& idx);

    bool Previous(uint& idx);

    bool Current(uint& idx);

    float CurrentZ();

    g3dPoint CurrentPoint() { return g3dPoint(); }

private:
    omiBlkBitVectTrav bitTrav;
};

#endif