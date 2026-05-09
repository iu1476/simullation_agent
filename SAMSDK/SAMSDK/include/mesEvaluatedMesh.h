/* -*- mode: c++ -*- */
#ifndef mesEvaluatedMesh_h
#define mesEvaluatedMesh_h

// Begin local includes
#include <mesEvaluatedData.h>
#include <omuAtom.h>
#include <typTypeTag.h>
#include <bmgAdoMesh.h>
#include <clsUid.h>


class ftrFeatureList;
class gdyDisplayData;
class gdyDisplayRep;
class gslMatrix;
class gslPoint;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class mesEvaluatedMesh : public mesEvaluatedData
{
public:

    ////////////////////////////////////////////////
    mesEvaluatedMesh(int instId);

    virtual ~mesEvaluatedMesh();

    virtual ftrEvaluatedData* Copy(const ftrFeatureList&) const;

    mesEvaluatedMesh* Copy(const ftrFeatureList& from_flist,
        bool lightweight,
        int instId) const;

    virtual void Delete();

    virtual gslBBox GetBBox(int suppressed_datums,
        const gslBBox& geom_box);

    // Constuct display model
    virtual void AppendDisplayData(gdyDisplayRep* display_rep,
        const ftrFeatureList* flist,
        uint inst_id,
        gslBBox& geom_box,
        const gslMatrix& trans);

    virtual void UpdateDisplayData(gdyDisplayRep* display_rep,
        const ftrFeatureList* flist,
        uint inst_id
    );

    virtual const bmeMesh* ConstGetMesh(const ftrFeatureList*)const;
    virtual bool MeshExists(const ftrFeatureList*)const;
    virtual bmeMesh* GetMesh(ftrFeatureList*);
    virtual void SetMesh(bmeMesh* mesh, ftrFeatureList*);
    virtual void DeleteMesh();
    virtual void SetTheoryOnGMs(const bdoTheory&);

    // make a copy of the mesh
    void Rewire(ftrFeatureList*);

    // returns true if mesh could be updated (or if orphan mesh)
    bool UpdateNativeMesh(const ftrFeatureList* flist);


    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;

    static typTypeTag      TypeId();

    mesEvaluatedMesh *          DeepCopy() const
    { return (mesEvaluatedMesh*)(this->mesEvaluatedData::DeepCopy()); }

private:

    bool IsMeshLoaded()const;

    // The mesh is held via a smart pointer to an Ado
    bmgAdoMeshHld _meshAdoHld;
    bool _meshOwner; /// < does this class 'own' the mesh?

    ////////////////////////////////////////////////
    // Prevent copying and assignment.
    mesEvaluatedMesh(const mesEvaluatedMesh&);
    mesEvaluatedMesh& operator=(const mesEvaluatedMesh&);


public:

    // Messaging/Database interface
    mesEvaluatedMesh(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

#endif  // #ifdef mesEvaluatedMesh_h
