/* -*- mode: c++ -*- */
#ifndef mgtMeshBackup_h
#define mgtMeshBackup_h

// Begin Local Includes
#include <gmeMeshUndoStack.h>
#include <bmgAdoMesh.h>
#include <omuVarrayInt.h>
#include <omuVarrayPtr.h>
#include <omiBlkBitVect.h>
// End Local Includes

// Forward declarations
class ftrFeatureList;
class gmeMesh;
class gmeRegenerationData;


class mgtMeshBackup : public gmeMeshUndoObject
{
public:

    // The mesh should only be deep-copied if it will be edited in place.
    // If the mesh will be replaced with a whole new mesh, don't ask for
    // a deep copy.  In that case an ADO will just increase the ref count.
    mgtMeshBackup(ftrFeatureList* flist, 
        uint instId,
        const QString& description,
        bool deepCopyMesh = true);

    virtual ~mgtMeshBackup();

    virtual bool Undo(ftrFeatureList* flist);

    virtual float Size() const;

protected:

    virtual void PrePost(const gmeMesh*);

    void CopyMeshSets(const ftrFeatureList* flist, uint instId, omuVarrayPtr& sets, omuVarrayInt& setIds) const;

    void UpdateMeshTimestamps(const gmeMesh* newMesh);

    void PostNewestNodes(const gmeMesh* oldMesh, gmeMesh* newMesh);
    void PostNewestElements(const gmeMesh* oldMesh, gmeMesh* newMesh);

    //
    // Class data
    //
    gmeMesh* _mesh; // 72
    bmgAdoMesh _meshAdo; // 80

    omuVarrayInt _setIds; // 120
    omuVarrayPtr _sets; // 152

    omiBlkBitVect _changedBits;  // 184 Track what this operation changes

};

#endif