/* -*- mode: c++ -*- */
#ifndef mshMesh_h
#define mshMesh_h

//
// Includes
//

//
// Begin local includes
//
#include <bmeTypes.h>
#include <bmeFEMElemList.h>
#include <bmeFEMFaceList.h>
#include <bmeFEMNodeList.h>

#include <gmeMesh.h>
#include <gmeTypes.h>

#include <gmlListComponent.h>

#include <mshInterfaceList.h>

#include <gdyTypes.h>

#include <omuVarrayPtr.h>
#include <cowListInt.h>

#include <typTypeTag.h>
#include <clsUid.h>

//
// Constants
//

//
// Class definition
//

class mshNodeData;
class mshDiscreteVertexArray;
class mshDiscreteCoedgeArray;
class mshDiscreteFaceArray;
class mshDiscreteCellArray;
class mshDiscreteEntity;
class mshInterface;
class mshDiscreteFace;
class mshDiscreteCoedge;
class mshReinforcement;

class bmeElementData;
class bmeElementClass;
class utiCoordCont3D;

class gmlGeometricModel;
class gmlGeometricComponent;
class gmlVertexGI;
class gmlCoedgeGI;
class gmlScopedGCBitVect;
class gmlGCBitVect;
class gmlFaceGI;
class gmlCellGI;

class gslMatrix;

class ftrFeatureList;
class mshReinforcement;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;


class mshMesh : public gmeMesh
{
public:
    mshMesh(const mshMesh&);

    mshMesh(uint Id,
        mshNodeData* nodes,
        bmeElementData* classes,
        bmeMeshType meshType,
        const gslMatrix* tform = NULL);

    virtual bmeMesh* VirtualCopy() const;

    virtual ~mshMesh();

    // Operators

    bool operator==(const mshMesh&) const;
    bool operator!=(const mshMesh&) const;
    mshMesh& operator=(const mshMesh&);

    // Member functions


        // add a node to the mesh at a given vertex
    void AddNodeAtVertex(const gmlVertexGI* this_vertex);

    // clean axi-symmetric parts - make sure nodes on axis don't have
    // negative x-coords
    void CleanAxiSymmetricMesh();

    void SetNodesTypesFromDGCs();

    uint* GetEdgesNodes(uint& num_nodes) const;

    void ProjectNodes(const gmlFaceGI* face,
        const uint* ce_nodes,
        const uint num_ce_nodes,
        const uint* org_ce_nodes,
        const uint num_org_ce_nodes) const;

    uint NumIncompatibleFaces() const;
    const mshInterface* GetIncompatibleFace(const uint)const;
    void GetIncompatibleFaces(const gmlListComponent& gcList,
        mshInterfaceList& oIncompatibleFaces) const;


    // Save the arrays of discrete vertices, discrete coedges and, 
    // discrete faces with this object
    void SetDvl(mshDiscreteVertexArray*);
    void SetDcel(mshDiscreteCoedgeArray*);
    void SetDfl(mshDiscreteFaceArray*);
    void SetDcl(mshDiscreteCellArray*);
    void SetIncompatibleFaces(mshInterfaceList*);

    //     int GetMeshElemIndexFromLabel(int userElemLabel) const;

    const mshReinforcement* FindReinforcement(const gmlGeometricComponent*,
        uint layerId) const;

    // Data access methods
    mshDiscreteVertexArray* Dvl() const;
    mshDiscreteCoedgeArray* Dcel() const;
    mshDiscreteFaceArray* Dfl() const;
    mshDiscreteCellArray* Dcl() const;
    mshInterfaceList* IncompatibleFaces() const;

    // update the discrete entities 
    virtual bool UpdateGCs(ftrFeatureList* fl, uint id);
    bool UpdateBackPointers();

    void UpdateIdsFromPtrs();

    void MoveIncompatibleFaces(const mshMesh& this_mesh);

    // These methods are used when writing out the input deck
    bmeFEMFaceList GetGCElemFaces(const gmlGeometricComponent* gc,
        gdySurfType surfType) const;
    bmeFEMElemList GetGCElements(const gmlGeometricComponent* gc) const;
    bmeFEMNodeList GetGCNodes(const gmlGeometricComponent* gc) const;

    bmeFEMEdgeList GetGCElemEdges(const gmlCoedgeGI* gc, bool allow_bndr) const;

    mshDiscreteFace* GetDiscreteFaceFromFace(const gmlFaceGI* ipFace,
        gdySurfType iFaceSide) const;

    const mshDiscreteFace* GetDiscreteFace(const gmlFaceGI* ipFace,
        const gmlCellGI* ipCell) const;


    // Get discrete entity corresponding to GC
    mshDiscreteEntity* GetDiscreteEntity(const gmlGeometricComponent*,
        bool allow_bndr) const;

    bool AreNodesInIncreasingParam(const gmlCoedgeGI* coedge,
        const uint* node_indices,
        const uint num_nodes) const;

    // return true if element orientation is updated
    bool UpdateElementOrientation();

    uint GetNumMeshedRegions(bool include_reinforcements = true) const;

    // return true if the given gc is meshed.
    bool IsMeshed(const gmlGeometricComponent* gc,
        bool allow_bndr) const;

    bool IsMeshed(const gmlGeometricComponent* gc) const;

    // Get the elements on the given GCs (scoped by layer Id)
    bmeFEMElemList GetElements(const gmlScopedGCBitVect& gcs) const;
    bmeFEMElemList GetElements(const gmlGCBitVect& gcs, uint layer = 0) const;
    bmeFEMElemList GetReinforcementElements(const gmlGCBitVect&, uint) const;

    // Checks if elems in class are on boundary only of mesh region
    virtual bool ElemClassIsPreview(uint classIndex) const;

    bool ContainsPreviewElems() const;
    double GetShortestElemEdgeOnBndrEdges() const;

    void SetDiscreteFacesOnCut(const gmlFaceGI*);
    void SetDiscreteCoedgesOnCut(const gmlCoedgeGI*);

    void DeriveIntProSeedsFromMesh() const;

    void RemoveAndRewireIds(const cowListInt& node_map,
        const cowListInt& elem_map);

    void RemoveAndRewireElemIds(const cowListInt& elem_map);

    void RemoveAndRewireNodeIds(const cowListInt& node_map);

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

    mshMesh* DeepCopy() const
    {
        return (mshMesh*)(this->bmeMesh::DeepCopy());
    }

private:

protected:

    // Array of discreted vertices, coedges and faces associated with 
    // the boundary of the mesh
    mshDiscreteVertexArray* dvl; // 536, 67
    mshDiscreteCoedgeArray* dcel; // 544, 68
    mshDiscreteFaceArray* dfl; // 552, 69
    mshDiscreteCellArray* dcl; // 560, 70

    // list of incompatible ineterfaces between faces
    mshInterfaceList* incompatibleFaces; // 568, 71

    void UpdateCatalog(const gmlGeometricModel* old_gm,
        const gmlGeometricModel* new_gm);

    void RewireInterfaces();
    void InitIsOrderedDiscreteCoedges();

    void FlipElementOrientation(mshDiscreteFace* df);
    void FlipElementOrientation(mshDiscreteCoedge* dce);
    void FlipElementOrientation(mshReinforcement* rnf);

    void GetAllDiscreteEntities(const gmlGeometricComponent* gc,
        omuVarrayPtr& deArray) const;
    void GetElemFacesOnCutFace(const gmlGeometricComponent* gc,
        gdySurfType surfType,
        bmeFEMFaceList& faceList) const;

public:

    // Messaging/Database interface
    mshMesh(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

#endif  // #ifdef mshMesh_h