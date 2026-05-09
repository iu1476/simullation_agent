/* -*- mode: c++ -*- */
// gdySingleCompHit.h
#ifndef gdySingleCompHit_h
#define gdySingleCompHit_h

// Begin local includes
#include <gdyCompositeHit.h>
#include <gdyVArrayZId.h>



// End local includes
class gdyZsortCompHit;

class gdySingleCompHit : public gdyCompositeHit 
{
public:

    // Constructor
    gdySingleCompHit(gdyHitRecType familytype,
        gdyCompHitType hittype,
        gdySurfType surftype,
        uint inst_id,
        uint entity_idx,
        float zval);

    gdySingleCompHit(const gdyCompositeHitCTX& ctx,
        uint entity_idx,
        float zval = 0,
        float x = 0,
        float y = 0,
        float z = 0);

    gdySingleCompHit(gdyZsortCompHit& zhit,
        uint hitIndex);
    gdySingleCompHit(const gdySingleCompHit&);


    virtual ~gdySingleCompHit() {}

    //pure virtual methods
    gdyCompositeHit* Copy() const;
    void AddHit(int id, float zvalue, float x = 0, float y = 0, float z = 0);
    uint HitCount() const;
    gdyCompHitTrav* CreateCompHitTrav() const;

    uint EntityIndex() const { return entityIndex; }
    float ZValue() const { return zValue; }
    float X()const { return x; }
    float Y()const { return y; }
    float Z()const { return z; }

private:
    uint entityIndex;
    float zValue;
    float x;
    float y;
    float z;

};


#endif /* gdySingleCompHit */
