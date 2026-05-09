/* -*- mode: c++ -*- */
// gdyZsortCompHit.h
#ifndef gdyZsortCompHit_h
#define gdyZsortCompHit_h

// Begin local includes
#include <gdyCompositeHit.h>
#include <gdyVArrayZId.h>
#include <g3dPoint.h>


// End local includes

class gdySingleCompHit;


class gdyZsortCompHit : public gdyCompositeHit 
{
public:

    // Constructor
    gdyZsortCompHit(gdyHitRecType familytype,
        gdyCompHitType hittype,
        gdySurfType surftype,
        uint inst_id);

    gdyZsortCompHit(const gdyCompositeHitCTX& ctx);

    gdyZsortCompHit(const gdyZsortCompHit&);


    virtual ~gdyZsortCompHit() {}

    //pure virtual methods
    gdyCompositeHit* Copy() const;
    void AddHit(int id, float zvalue, float x = 0, float y = 0, float z = 0);
    void AddHit(const gdySingleCompHit& singleHit);
    uint HitCount() const;
    gdyCompHitTrav* CreateCompHitTrav() const;
    void RemoveId(int id);


    // methods
    void AddZHit(gdyZId zid) { zIds[hitCount++] = zid; }
    void Sort();
    gdyZId GetHit(int i) const { return zIds[i]; }
    gdyZId PopHit(int i);
    uint GetHitId(int i) const { return zIds[i].id; }
    float GetHitZ(int i) const { return zIds[i].zval; }
    g3dPoint GetPoint(int i)const;


private:
    gdyVArrayZId zIds; // 88
    int hitCount; // 120, 30

};

#endif /* gdyZsortCompHit */