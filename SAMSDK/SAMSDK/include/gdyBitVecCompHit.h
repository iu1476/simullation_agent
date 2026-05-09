/* -*- mode: c++ -*- */
#ifndef gdyBitVecCompHit_h
#define gdyBitVecCompHit_h

// Begin local includes
#include <gdyCompositeHit.h>
#include <omiBlkBitVect.h>


// End local includes
class gdySingleCompHit;


class gdyBitVecCompHit : public gdyCompositeHit
{
public:

    // Constructor
    gdyBitVecCompHit(gdyHitRecType familytype,
        gdyCompHitType hittype,
        gdySurfType surftype,
        uint inst_id);

    gdyBitVecCompHit(const gdyCompositeHitCTX& ctx);

    gdyBitVecCompHit(const gdyBitVecCompHit&);


    virtual ~gdyBitVecCompHit() {};

    //pure virtual CompositeHit methods
    gdyCompositeHit* Copy() const;
    void AddHit(int id, float zvalue = 0, float x = 0, float y = 0, float z = 0);

    void AddHit(gdySingleCompHit& singleHit);
    uint HitCount() const;
    gdyCompHitTrav* CreateCompHitTrav() const;


    // methods
    void AddId(int id) { bitVector.SetBit(id); }
    bool GetId(int id) { return bitVector.GetBit(id); }
    void RemoveId(int id) { bitVector.UnsetBit(id); }
    void ClearHits() { bitVector.Clear(); }
    void AddHits(const omiBlkBitVect& bitvect) { bitVector |= bitvect; }
    void SubtractHits(const omiBlkBitVect& bitvect) { bitVector -= bitvect; }
    void IntersectHits(const omiBlkBitVect& bitvect) { bitVector &= bitvect; }
    bool ContainsHits(const omiBlkBitVect& bitvect) { return bitVector.Contains(bitvect); }
    const omiBlkBitVect* BitVector() const { return &bitVector; }
private:
    omiBlkBitVect  bitVector;

};


#endif /* gdyBitVecCompHit_h */