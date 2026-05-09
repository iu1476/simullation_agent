/* -*- mode: c++ -*- */
#ifndef dgbKDisplayGroupInstance_h
#define dgbKDisplayGroupInstance_h

//
// Begin Local includes
//

#include <dgbKDisplayGroupObserver.h>

#include <omiBlkBitVect.h>
#include <omuVarrayInt.h>

#include <cowListInt.h>

//
// SECTION: Forward declarations
//
class dgbKDisplayGroupInstanceCat;
class dgbKDisplayGroup;
class gdyCompositeHitSet;
class bmeFEMNodeList;
class bmeFEMElemList;
class bmeFEMFaceList;
class bmeFEMEdgeList;

class dgbKDisplayGroupInstance : public dgbKDisplayGroupObserver
{
public:
    virtual ~dgbKDisplayGroupInstance();

    int ObjId() const { return objId; }

    virtual const omiBlkBitVect& DisplayVert(int instId) const;
    virtual const omiBlkBitVect& DisplayEdge(int instId) const;
    virtual const omiBlkBitVect& DisplayFace(int instId) const;
    virtual const omiBlkBitVect& DisplayCell(int instId) const;
    virtual const omiBlkBitVect& DisplayRefPt(int instId) const;
    virtual bool DisplayRefPt(int instId, int refPtId) const;

    virtual const bmeFEMFaceList* DisplayInstSurfFaceList(int instId) const;
    virtual const bmeFEMEdgeList* DisplayInstSurfEdgeList(int instId) const;

    virtual const bmeFEMElemList* DisplayInstElement(int instId) const = 0;

    virtual const bmeFEMNodeList* DisplayInstNode(int instId) const = 0;

    virtual const omiBlkBitVect& DisplayDatum(int instId) const;
    virtual bool DisplayDatum(int instId, int datumIndex) const;

    virtual const gdyCompositeHitSet* DisplayHitSet() const;

    // need to pass a bme_Mesh ptr to the following method
    virtual bool DisplayFullMesh(const void*, int) const;

    // need to pass a gml_GeometricModel to the follwoing method
    virtual bool DisplayFullGM(const void*, int) const;

    // shows whole model?
    bool IsDefault()const;

    virtual bool UpdateDisplay(bool skipWarnings = false) = 0;

    virtual bool Verify(dgbKDisplayGroup* displayGroup) const = 0;

    bool GetLock() const { return isOptionsLocked; }
    void SetLock(bool val) { isOptionsLocked = val; }

protected:
    // Used to indicate whether a full pass through the exptree is required
    bool processTop; // 16

    dgbKDisplayGroupInstance(int id,
        dgbKDisplayGroupInstanceCat* _dgInstCat);

    void NotifyObserverDGChanged();
    void NotifyObserverDGDeleted();

    void NotifyObserverDGRenamed();

    QString ObserverName();

    void SetSpecifiedEntity(bool elem, bool surf, bool node);
    void SetDisplayEntity(bool hasElem, bool hasSurf, bool hasNode, bool hasDatum, bool hasConstraint);
    void SetEntityChanged(bool insts, bool classes);
    void ResetEntityChanged();

    const dgbKDisplayGroupInstanceCat* DgInstCat() const { return dgInstCat; }

private:

    // reference to the instance catalog
    dgbKDisplayGroupInstanceCat* dgInstCat; // 24, 3
    int objId; // 32, 8

    bool isOptionsLocked; // 36

    // secret
    dgbKDisplayGroupInstance(const dgbKDisplayGroupInstance& copy);

    // to prevent compilation errors
    omiBlkBitVect dummy; // 40
};

#endif // #ifndef dgbKDisplayGroupInstance_h