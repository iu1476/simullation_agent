/* -*- mode: c++ -*- */
#ifndef ftrCommandTable_h
#define ftrCommandTable_h

// Begin local includes

#include <omuTablePtr.h>
#include <omuAtom.h>
#include <omuPrimitive.h>
#include <omiSingleton.h>
#include <gdyTypes.h>
#include <gdyCompositeHit.h>
#include <ftrPrimaryObjShortcut.h>


// Forward Declarations

class ftrPrimaryObject;
class basNewModel;
class QString;
class ftrCommand;
class ftrFeatureList;
class gdyDisplayRep;

//
// Class definition
//

class ftrCommandTable : public omiSingleton<ftrCommandTable>
{
    friend class omiSingleton<ftrCommandTable>;

public:

    virtual ~ftrCommandTable();

    /// register and unregister object to do module specifc regenerations
    void RegisterCommand(const ftrCommand*);
    void UnregisterCommand(const omuAtom& key);
    ftrCommand* GetCommand(const omuAtom& key);


    /// let observers (like mesh) do some work before and after regenerate
    void ExecutePostRegenerate(ftrPrimaryObject* prim_obj, basNewModel& model);
    void ExecutePostVirtualTopology(ftrPrimaryObject* prim_obj);
    void ExecutePreRegenerate(ftrPrimaryObject* prim_obj);
    void ExecuteRewire(ftrPrimaryObject* prim_obj);
    void ExecuteCopy(ftrPrimaryObject* prim_obj);

    /// this should be encapsulated in different commands
    ///  remove from here
    void SetTarget(uint instance_id);
    void SetTargetIsPrimaryObject();
    void SetTargetIsPartInstance();
    void ClearTargets();
    void ClearUndoCache(const ftrFeatureList* flist, uint inst_id);
    omuPrimitive* GetElementFaces(const ftrPrimaryObjShortcut&, uint inst_id,
        uint face_id, gdySurfType face_side);

    omuPrimitive* GetNodes(const ftrPrimaryObjShortcut&, uint inst_id,
        uint face_id, gdySurfType face_side);
    omuPrimitive* GetNodes(const ftrPrimaryObjShortcut& poSC, uint instId,
        uint gcId, gdyCompHitType gcType)const;
    omuPrimitive* GetElements(const ftrPrimaryObjShortcut& poSC, uint instId,
        uint gcId, gdyCompHitType gcType)const;

    void InvalidateMeshSets(const ftrFeatureList* flist, uint instId);

protected:

private:

    // the regenerationTable is not saved to database
    omuTablePtr* regeneration_table;

    // private constructor - see guidelines in omiSingleton
    ftrCommandTable();

    //////////////////
    // Hidden
    ftrCommandTable(const ftrCommandTable&);
    ftrCommandTable& operator=(const ftrCommandTable&);
    int operator==(const ftrCommandTable&) const;
    int operator!=(const ftrCommandTable&) const;

};

#endif  // #ifdef ftrCommandTable_h