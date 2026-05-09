/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: dgpKDisplayGroupInstance.h
//
// Description:
//
//    Header file for defining dgpKDisplayGroupInstance class for use in the
// storing the requested display group settings.
//
//

#ifndef dgpKDisplayGroupInstance_h
#define dgpKDisplayGroupInstance_h

//
// SECTION: System includes
//

//
// Begin Local includes
//
#include <dgbKDisplayGroupInstance.h>
#include <omiIntTablePtr.h>
#include <cowListInt.h>
#include <gdyCompositeHitSet.h>
#include <omiGetTimeOfDay.h>

//
// SECTION: Forward declarations
//
class dgpKLeafState;
class dgbKDisplayGroup;
class dgpKDisplayGroupInstanceCat;
class gdyDisplayRep;
class bmeFEMFaceList;
class bmeFEMEdgeList;

//
// SECTION: Class definition
//

class dgpKDisplayGroupInstance : public dgbKDisplayGroupInstance
{
    friend class dgpKDisplayGroupInstanceCat;

public:
    ~dgpKDisplayGroupInstance();

    unsigned int NumLeafStates() const { return _displayInstInfo.Size(); }
    bool HasLeafState(int instId) const { return _displayInstInfo.IsMember(instId); }

    // Access methods
    const omiBlkBitVect& DisplayVert(int instId) const;
    const omiBlkBitVect& DisplayEdge(int instId) const;
    const omiBlkBitVect& DisplayFace(int instId) const;
    const omiBlkBitVect& DisplayCell(int instId) const;
    const omiBlkBitVect& DisplayRefPt(int instId) const;
    bool DisplayRefPt(int instId, int refPtId) const;

    const bmeFEMFaceList* DisplayInstSurfFaceList(int instId) const;
    const bmeFEMEdgeList* DisplayInstSurfEdgeList(int instId) const;

    const bmeFEMElemList* DisplayInstElement(int instId) const;
    const bmeFEMNodeList* DisplayInstNode(int instId) const;

    const omiBlkBitVect& DisplayDatum(int instId) const;
    bool DisplayDatum(int instId, int datumIndex) const;

    virtual void UpdateObserverProcessAll();
    virtual void UpdateObserverProcessTop();

    void Unload();
    void UpdateDgFromDisplayRep(const gdyDisplayRep& rep);

    const gdyCompositeHitSet* DisplayHitSet() const;
    bool DisplayFullMesh(const void*, int) const;
    bool DisplayFullGM(const void*, int) const;

    virtual bool UpdateDisplay(bool skipWarnings = false); // dummy arguments

    bool Update();

    virtual bool Verify(dgbKDisplayGroup* dg) const;

    const dgpKLeafState* ConstGetLeafState(int pageId) const;

private:

    void ResetLeafState();

    // Timestamp
    void UpdateTimeStamp() { current_timestamp = omiGetTimeCounter(); }
    double GetTimeStamp() const { return current_timestamp; }
    double current_timestamp; // 88, 11

    dgpKLeafState* GetLeafState(int pageId);

    // _displayInstInfo will be used for obtaining the bits
    omiIntTablePtr  _displayInstInfo; // 96

    int  _vpId; // 120, 40

    gdyCompositeHitSet displayHitSet; // 128

    // secret
    dgpKDisplayGroupInstance(int id, int vpId, dgbKDisplayGroup* dg, dgbKDisplayGroupInstanceCat* dgInstCat);
    dgpKDisplayGroupInstance(const dgpKDisplayGroupInstance&);
};

#endif // #ifndef dgpKDisplayGroupInstance_h