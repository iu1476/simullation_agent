/* -*- mode: c++ -*- */
#ifndef gdySglCompHitTrav_h
#define gdySglCompHitTrav_h

// definition for SingleCompHit traversal
// implementation

// Begin local includes
#include <gdyCompHitTrav.h>

// End local includes
class gdySingleCompHit;

class gdySglCompHitTrav : public gdyCompHitTrav
{
public:

    // Constructor
    gdySglCompHitTrav(const gdySingleCompHit* hit);

    ~gdySglCompHitTrav() {}

    //virtual methods
    bool First(uint& idx);

    bool Last(uint& idx);

    bool Next(uint& idx);

    bool Previous(uint& idx);

    bool Current(uint& idx);

    float CurrentZ();

    g3dPoint CurrentPoint();

private:
    int singleIdx;
    float singleZ;
    g3dPoint pnt;
};

#endif
