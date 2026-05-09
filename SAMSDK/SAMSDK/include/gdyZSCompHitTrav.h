/* -*- mode: c++ -*- */
#ifndef gdyZSCompHitTrav_h
#define gdyZSCompHitTrav_h

// definition for ZsortCompHit traversal
// implementation

// Begin local includes
#include <gdyCompHitTrav.h>

// End local includes
class gdyZsortCompHit;

class gdyZSCompHitTrav : public gdyCompHitTrav
{
public:

    // Constructor
    gdyZSCompHitTrav(const gdyZsortCompHit* hit);

    ~gdyZSCompHitTrav() {}

    //virtual methods
    bool First(uint& idx);

    bool Last(uint& idx);

    bool Next(uint& idx);

    bool Previous(uint& idx);

    bool Current(uint& idx);

    float CurrentZ();

    g3dPoint CurrentPoint();

private:
    int currentIdx;
    uint numIdx;
    const gdyZsortCompHit* zCompHit; //pointer to class for traversal
};

#endif