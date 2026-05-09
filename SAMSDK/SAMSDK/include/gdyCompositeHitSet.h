/* -*- mode: c++ -*- */
#ifndef gdyCompositeHitSet_h
#define gdyCompositeHitSet_h

// definition for CompositeHitSet class
// this is a container of composite hits

// Begin local includes
#include <cowListInt.h>
#include <omuVarrayPtr.h>
#include <gdyHitRecord.h>
#include <g3dPoint.h>

// End local includes

class gdyCompHitTrav;
class gdyCompositeHit;
class gdyCompositeHitCTX;
class omiBlkBitVect;

//this is a gdyHitRecord to allow a CompositeHitSet to be passed around in a generic
//fashion with non-composite hits via the nasty GetHitRecords( omuVArrayPtr& ) interfaces

class gdyCompositeHitSet : public gdyHitRecord
{
public:

    // Constructor
    gdyCompositeHitSet();

    gdyCompositeHitSet(const gdyCompositeHitSet& hitset);

    ~gdyCompositeHitSet();

    gdyCompositeHitSet& operator = (const gdyCompositeHitSet&);

    bool FirstHit();

    bool LastHit();

    bool NextHit();

    bool PreviousHit();

    bool CurrentHit(gdyCompositeHitCTX& hitctx,
        uint& entity_id,
        float& zvalue, g3dPoint* point = NULL) const;

    uint NumCompositeHits() const;

    uint HitCount() const;

    void  ClearAll(); // deletes all composite hits contained

    void  DropAll(); //Drops references to all hits contained <--- Be sure these are deleted elsewhere

    void  AddCompositeHit(gdyCompositeHit* comphit);  //boolean addition

    void  SubtractCompositeHit(gdyCompositeHit* comphit); // boolean subtraction

    void  RemoveCompositeHit(gdyCompositeHit* comphit);  //simply removes any reference to hit

    void  AppendCompositeHit(gdyCompositeHit* comphit);  //simply appends reference to end of list

    gdyCompositeHit* GetCompHitPtr(uint i) const
    {
        return (gdyCompositeHit*)(*hitArray)[i];
    }

    void AddHit(const gdyCompositeHitCTX& context,
        uint entity_id,
        double zvalue = 0e0,
        float x = 0,
        float y = 0,
        float z = 0);

    void AddBitVecHit(gdyCompositeHitCTX context,
        const omiBlkBitVect& bitvec);

    bool GetNthHit(uint index,
        gdyCompositeHitCTX& context,
        uint& entity_id,
        g3dPoint& pnt)const;

    bool GetBitVecHit(const gdyCompositeHitCTX& context,
        uint entity_id);

    bool IsZsortMember(const gdyCompositeHitCTX& context,
        uint entity_id) const;

    void RemoveBitVecHit(const gdyCompositeHitCTX& context,
        uint entity_id);

    void RemoveSingleEntity(const gdyCompositeHitCTX& ctx,
        uint entity_id,
        bool ignoreAttributes = false);

    void SortZsortHits();

    //simple const method for getting the first hit definition
    bool GetFirstHit(gdyCompositeHitCTX&, uint&, float&) const;

    //boolean operations for hitsets
    void AddCompositeHitSet(const gdyCompositeHitSet&);
    void SubtractCompositeHitSet(const gdyCompositeHitSet&);
    void IntersectCompositeHitSet(const gdyCompositeHitSet&,
        bool ignoreSurfaces = false);
    bool ContainsCompositeHitSet(const gdyCompositeHitSet&);

    void SetInstanceId(int instId);


    void Print() const;

    gdyCompositeHit* FindCompositeHit(const gdyCompositeHitCTX& hitctx,
        bool ignoreSurfaces = false) const;

    void GetContentCount(int& numCells, int& numFaces, int& numEdges, int& numVerts,
        int& numRefPts, int& numElems, int& numNodes, int& numBodies, int& numInstances, bool includeVirtual = true);

    cowListInt InstanceIds(bool includeRefPoints = true) const;

private:
    bool UpdateCurrentTrav(int hitidx);

    int           currentTravIndex; // 32, 8
    gdyCompHitTrav* currentTrav; // 40, 5

    omuVarrayPtr* hitArray; // 48, 6
    gdyCompositeHit* currentHit; // 56, 7

    gdyCompositeHit* GetCompositeHit(const gdyCompositeHitCTX& hitctx);
};

#endif
