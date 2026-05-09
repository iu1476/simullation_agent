/* -*- mode: c++ -*- */
#ifndef gdyCompHitTrav_h
#define gdyCompHitTrav_h

// definition for CompositeHit traversal
// abstract interface 

// Begin local includes
#include <g3dPoint.h>

// End local includes

class gdyCompHitTrav
{
public:

    // Constructor
    gdyCompHitTrav() {}

    virtual ~gdyCompHitTrav() {}

    //pure virtual methods
    virtual bool First(uint& idx) = 0;

    virtual bool Last(uint& idx) = 0;

    virtual bool Next(uint& idx) = 0;

    virtual bool Previous(uint& idx) = 0;

    virtual bool Current(uint& idx) = 0;

    virtual float CurrentZ() = 0;

    virtual g3dPoint CurrentPoint() = 0;

};

#endif