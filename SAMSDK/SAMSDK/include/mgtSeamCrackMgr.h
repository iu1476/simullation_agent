/* -*- mode: c++ -*- */
#ifndef mgtSeamCrackMgr_h
#define mgtSeamCrackMgr_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//

// Begin local includes
#include <gmlInstanceGC.h>

//
// Constants
//

//
// Forward declerations
//

class ftrPrimaryObject;
class gdy_CompositeHitSet;
class gmlVertexGI;
class gmlCoedgeGI;
class gmlGeometricModel;
class mshMesh;
class mshDiscreteFace;
class mshDiscreteCoedge;
class mshPolyCurve;
class mshPolyFace;
class omiBlkBitVect;

//
// Class definition
//

class mgtSeamCrackMgr
{
public:


    //
    // Constructors, Destructor
    //
    mgtSeamCrackMgr();
    virtual ~mgtSeamCrackMgr();


    //
    // Member functions
    //
    bool CreateSeamCrack(ftrPrimaryObject* po,
        const gdy_CompositeHitSet* selections);

    bool DeleteSeamCrack(ftrPrimaryObject* po,
        const gdy_CompositeHitSet* selections);

    bool HasSeamCrack(gmlListInstanceGC& gcs) const;

    bool ContainSeamCrack(gmlListInstanceGC& gcs) const;

    bool ContainSeamCrack(const gmlGeometricComponent** gcs,
        uint num_gcs) const;
    bool ContainSeamCrack(const gmlGeometricModel* gm) const;

    bool Has3DEdges2DFaces(gmlListInstanceGC& gcs) const;

    bool HasBndrEdgesFaces(gmlListInstanceGC& gcs) const;

    bool ValidSeamCrackTopology(gmlListInstanceGC& gcs) const;

    void GetSeamEdges(const gmlGeometricModel* gm,
        omiBlkBitVect& edge_bits) const;

    bool UnzipMesh(mshMesh* mesh,
        gmlListInstanceGC& seam_gcs);

    void GetGCsToUnzip(mshMesh* mesh,
        const uint inst_id,
        const gmlGeometricComponent** gcs,
        uint num_gcs,
        gmlListInstanceGC& seam_gcs) const;

protected:

private:

    uint numInst;

    // array of seam edges, one list per instance. newSeamGCs contains
    // only the gcs that did not have the seam attribute before. 
    // (we don't want to unzip the meshes twice
    gmlListInstanceGC* seamGCs;
    gmlListInstanceGC* newSeamGCs;

    bool partCrack;

    bool ValidSeamEdgeTopology(const gmlVertexGI* vrt,
        gmlListInstanceGC& crack_edges) const;

    bool ValidSeamEdgesTopology(gmlListInstanceGC& crack_edges) const;

    bool ValidSeamFaceTopology(const gmlCoedgeGI* this_ce,
        gmlListInstanceGC& crack_faces) const;

    bool ValidSeamFacesTopology(gmlListInstanceGC& crack_faces) const;

    void SetSeamEntities(const ftrPrimaryObject* po,
        const gdy_CompositeHitSet* selections);

    void DeletePartiallyMeshed(ftrPrimaryObject* po) const;

    void AssignSeamCrackAttribs(ftrPrimaryObject* po);

    void DeleteSeamCrackAttribs(ftrPrimaryObject* po);

    bool UnzipMesh(ftrPrimaryObject* po);

    bool UnzipAtVertex(const gmlVertexGI* vrt) const;

    bool UnzipMeshAlongPC(mshMesh* mesh,
        mshPolyCurve* pc) const;

    bool UnzipMeshAlongEdges(mshMesh* mesh,
        gmlListInstanceGC& seam_edges) const;

    bool UnzipMeshAlongFaces(mshMesh* mesh,
        gmlListInstanceGC& seam_edges) const;

    bool UnzipMeshAlongPF(mshMesh* mesh,
        mshPolyFace* pf) const;

    bool UnzipAtCoedge(const gmlCoedgeGI* ce,
        mshPolyFace* pf) const;

    void DeleteMeshed(ftrPrimaryObject* po) const;

    void AddDiscreteCoedgesInsideSeam(mshMesh* mesh,
        const gmlCoedgeGI** internal_seam_ce,
        const uint num_internal_seam_ce) const;

    void AddDiscreteCoedgeInsideSeam(mshMesh* mesh,
        const gmlCoedgeGI* internal_seam_ce,
        mshDiscreteCoedge* dce,
        const mshDiscreteFace* df1,
        const mshDiscreteFace* df2) const;

    uint* GetElemIdsOnDFace(mshMesh* mesh,
        const mshDiscreteCoedge* dce,
        const mshDiscreteFace* df) const;

    // not implemented
    mgtSeamCrackMgr(const mgtSeamCrackMgr&);
    mgtSeamCrackMgr& operator=(const mgtSeamCrackMgr&);
    bool operator==(const mgtSeamCrackMgr&) const;
    bool operator!=(const mgtSeamCrackMgr&) const;
};

bool mgtHasSeamCrack(const ftrPrimaryObject* po, const gdy_CompositeHitSet* selections);


#endif  // #ifdef mgtSeamCrackMgr_h