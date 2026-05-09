/* -*- mode: c++ -*- */
#ifndef ftrCommand_h
#define ftrCommand_h

// Begin local includes

#include <omuAtom.h>
#include <omuPrimitive.h>
#include <cowListInt.h>
#include <gdyTypes.h>
#include <ftrPrimaryObjShortcut.h>
#include <gdyCompositeHit.h>


// Forward Declarations

class ftrPrimaryObject;
class ftrFeatureList;
class QString;
class basNewModel;


//
// Class definition
//

class ftrCommand
{

public:

    // Constructor, Destructor
    ftrCommand();
    virtual ~ftrCommand();

    virtual const omuAtom& Type() const = 0;

    // let observers (like mesh) do some work before and after regenerate
    virtual void ExecutePreRegenerate(ftrPrimaryObject*) = 0;
    virtual void ExecutePostRegenerate(ftrPrimaryObject*, basNewModel&) = 0;

    virtual void ExecutePreVirtualTopology(ftrPrimaryObject*);
    virtual void ExecutePostVirtualTopology(ftrPrimaryObject*);

    virtual void ExecuteRewire(ftrPrimaryObject*) = 0;
    virtual void ExecuteCopy(ftrPrimaryObject*) = 0;

    virtual const ftrFeatureList* GetAssyFtrList(const QString& iModelName) { return 0; }
    virtual cowListInt GetInstanceIds(const QString& iModelName, const QString& iPartName)
    {
        return cowListInt();
    }

    virtual void UpdateTransientData(ftrPrimaryObject* po, const QString& modelName);

    virtual omuPrimitive* GetElementFaces(const ftrPrimaryObjShortcut&, uint inst_id,
        uint face_id, gdySurfType face_side) const 
    {
        return 0;
    }

    virtual omuPrimitive* GetNodes(const ftrPrimaryObjShortcut&, uint inst_id,
        uint face_id, gdySurfType face_side) const 
    {
        return 0;
    }
    virtual omuPrimitive* GetNodes(const ftrPrimaryObjShortcut& poSC, uint instId,
        uint gcId, gdyCompHitType gcType)const 
    {
        return 0;
    }
    virtual omuPrimitive* GetElements(const ftrPrimaryObjShortcut& poSC, uint instId,
        uint gcId, gdyCompHitType gcType)const 
    {
        return 0;
    }


    // set the target domain
    void SetTarget(uint instance_id);
    void SetTarget(uint* instance_ids, uint num_inst_ids);
    void SetTarget(const cowListInt& instIds);

    void ClearTargets();
    virtual void ClearUndoCache(const ftrFeatureList* flist, uint inst_id) const {}

    void SetTargetIsPrimaryObject();
    void SetTargetIsPartInstance();

    virtual void InvalidateMeshSets(const ftrFeatureList* flist, uint instId) {}

protected:

    cowListInt instanceIds;

    bool targetIsPartInstance;
    bool targetIsPrimaryObject;

private:


};

#endif  // #ifdef ftrCommand_h