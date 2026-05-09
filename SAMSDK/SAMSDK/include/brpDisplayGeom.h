///////////////////////////////////////////////////////////////////////////////
#ifndef brpDisplayGeom_h
#define brpDisplayGeom_h

//
// Includes
//

// Begin local includes
#include <omuAtom.h>
#include <gdyDisplayData.h>
#include <gdyReinforcement.h>
#include <omuVarrayPtr.h>
#include <cowListString.h>

// Forward Declarations
class brpBody;
class brpHitRecord;
class gmlGeometricComponent;
class gslBBox;
class omiBlkBitVect;

class brpDisplayGeom : public gdyDisplayData
{

public:

    // Constructor, Destructor
    brpDisplayGeom(
        uint instanceId,
        uint tstamp,
        const gdyDisplayRep* drep
    );
    virtual ~brpDisplayGeom();

    // Type
    virtual omuAtom Type() const { return ("brpDisplayGeom"); }
    virtual omuAtom EvalType() const { return ("brpEvaluatedGeom"); }

    // Add
    void AddBody(brpBody* b) { bodies.Add(b); }
    void AddReinforcements(const gdyReinforcementArray& rArray)
    {
        reinforcements = &rArray;
    }
    cowListString GetReinforcementsOnGC(const gmlGeometricComponent*)const;

    // Query
    void GetBodies(omuVarrayPtr*) const; // Varray of brpBody*
    brpBody* GetBody(uint pid) const;
    uint InstanceId() const { return instanceId; }

    void ComputeBBox(gslBBox& bbox,
        const omiBlkBitVect* edgeVect,
        const omiBlkBitVect* faceVect)const;
    void ComputeRefPtBBox(gslBBox& bbox,
        const omiBlkBitVect* refPtVect)const;


    // Command utility (returns -1 in case of error)
    int GetJournalNum(const brpHitRecord*) const;

    /*     const gdyReinforcementArray& GetReinforcements()const */
    /*     {return *reinforcements;} */

private:

    omuVarrayPtr bodies; // 24
    uint instanceId; // 56, 14
    const gdyReinforcementArray* reinforcements; // 64, 8

    //////////////////
    // Hidden
    brpDisplayGeom(const brpDisplayGeom&);
    brpDisplayGeom& operator=(const brpDisplayGeom&);
    int operator==(const brpDisplayGeom&) const;
    int operator!=(const brpDisplayGeom&) const;
};


#endif  // #ifdef brpDisplayGeom_h