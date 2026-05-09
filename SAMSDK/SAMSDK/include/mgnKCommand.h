/* -*- mode: c++ -*- */
#ifndef mgnKCommand_h
#define mgnKCommand_h

// Begin local includes

#include <ftrCommand.h>
#include <ftrPrimaryObjShortcut.h>
#include <gmlGeometricComponent.h>
#include <omuAtom.h>

// Forward Declarations

class mgnKPrimaryObject;
class mgtMeshPart;
class QString;
class gdyDisplayRep;
class ftrPrimaryObject;
class mshDiscreteFace;

//
// Class definition
//

class mgnKCommand : public ftrCommand
{

public:

    // Constructor, Destructor
    mgnKCommand();
    virtual ~mgnKCommand();

    const omuAtom& Type() const { return type_atom; }
    void ExecutePreRegenerate(ftrPrimaryObject*);
    void ExecutePostRegenerate(ftrPrimaryObject*, basNewModel&);
    void ExecutePreVirtualTopology(ftrPrimaryObject*);
    void ExecutePostVirtualTopology(ftrPrimaryObject*);
    void ExecuteRewire(ftrPrimaryObject*);
    void ExecuteCopy(ftrPrimaryObject*);

    const ftrFeatureList* GetAssyFtrList(const QString& iModelName);
    cowListInt GetInstanceIds(const QString& iModelName, const QString& iPartName);

    void UpdateTransientData(ftrPrimaryObject* po,
        const QString& modelName);

    virtual void ClearUndoCache(const ftrFeatureList* flist,
        uint inst_id) const;

    virtual void InvalidateMeshSets(const ftrFeatureList* flist, uint instId);

    omuPrimitive* GetElementFaces(const ftrPrimaryObjShortcut&, uint inst_id,
        uint face_id, gdySurfType face_side) const;
    omuPrimitive* GetNodes(const ftrPrimaryObjShortcut&, uint inst_id,
        uint face_id, gdySurfType face_side) const;
    omuPrimitive* GetNodes(const ftrPrimaryObjShortcut&,
        uint instId, uint gcId, gdyCompHitType gcType)const;
    omuPrimitive* GetElements(const ftrPrimaryObjShortcut&,
        uint instId, uint gcId, gdyCompHitType gcType)const;

protected:

private:

    // Type Information
    omuAtom type_atom;

    void PostRegeneratePrimaryObject(ftrPrimaryObject* primary_obj,
        basNewModel& model) const;
    void PostRegeneratePart(mgtMeshPart& part) const;

    void RewireMeshPrimaryObject(ftrPrimaryObject* primary_obj) const;
    void CopyMeshPrimaryObject(ftrPrimaryObject* primary_obj) const;
    void CopyMeshPartInstance(ftrPrimaryObject* primary_obj,
        uint instId) const;

    bool TransientMeshDataDrawn(const ftrPrimaryObject*) const;

    void GetFaceCodes(mshDiscreteFace* pDiscFace, qint8*& oElemFaceCodes) const;

};

#endif  // #ifdef mgnKCommand_h