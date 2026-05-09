/* -*- mode: c++ -*- */
#ifndef mshDiscreteFace_h
#define mshDiscreteFace_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//


// Begin local includes

#include <omiBlkBitVect.h>
#include <typTypeTag.h>
#include <mshDiscreteEntity.h>
#include <omuPrimEnum.h>
#include <clsUid.h>


class bmeFEMFaceList;

//
// Constants
//

//
// Type definitions
//

typedef enum
{
    mshDFUniform,              // related mesh is uniform
    mshDFQuasiUniform,         // related mesh contains one traingular element
    mshDFOneWayTransition,     // related mesh is a one way transition
    mshDFTwoWayTransition,     // related mesh is a one way transition
    mshDFComplex               // related mesh is not a supported primitive type
} mshDFMeshType;

//
// Class definition
//

class mshMesh;
class mshMesh2D;
class bmeElementData;
class bmeFEMNodeList;

class gmlFaceGI;
class gmlCellGI;

//
// Class definition
//

class ftrFeature;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class mshDiscreteFace
    : public mshDiscreteEntity
{
public:
    // Constructors, Destructor

    mshDiscreteFace();

    mshDiscreteFace(const mshDiscreteFace& df);

    mshDiscreteFace(const gmlFaceGI*,
        const mshDiscreteFace**,
        const uint num_dfaces,
        const uint num_nodes);

    // construct a domain DiscreteFace - the face codes are not provided
    // Deep copies are applied
    mshDiscreteFace(const gmlFaceGI* this_face,
        const uint number_of_nodes,
        const uint number_of_elements,
        const uint* nodes,
        const uint* elements);

    mshDiscreteFace(const gmlFaceGI* this_face,
        const gslPoint& face_pt,
        const uint number_of_nodes,
        const uint number_of_elements,
        const uint* nodes,
        const uint* elements);


    // construct a boundary DiscreteFace - the face codes are provided
    // Deep copies are applied
    mshDiscreteFace(const gmlFaceGI* this_face,
        const gmlCellGI* this_cell,
        const uint number_of_nodes,
        const uint number_of_elements,
        const uint* nodes,
        const uint* elements,
        const qint8* face_codes);

    mshDiscreteFace(const gmlFaceGI* this_face,
        const gslPoint& face_pt,
        const gmlCellGI* this_cell,
        const gslPoint& cell_pt,
        const uint number_of_nodes,
        const uint number_of_elements,
        const uint* nodes,
        const uint* elements,
        const qint8* face_codes);

    mshDiscreteFace(const mshMesh2D*,
        const gmlFaceGI*);

    ~mshDiscreteFace();

    // Operators 

    mshDiscreteFace& operator=(const mshDiscreteFace&);
    bool operator==(const mshDiscreteFace&) const;
    bool operator!=(const mshDiscreteFace&) const;

    // Member functions


        // 
        // The next Set methods apply a shallow copy. Only pointers are copied.
        //
    void SetDataMembers(const gmlFaceGI* this_face,
        const gmlCellGI* this_cell,
        const uint num_nodes,
        const uint num_elem,
        uint* nodes,
        uint* elements,
        qint8* codes);

    void SetDataMembers(const gmlFaceGI* this_face,
        const gslPoint& face_pt,
        const gmlCellGI* this_cell,
        const gslPoint& cell_pt,
        const uint num_nodes,
        const uint num_elem,
        uint* nodes,
        uint* elements,
        qint8* codes);

    void SetDataMembers(const gmlFaceGI* this_face,
        const uint num_nodes,
        const uint num_elem,
        uint* nodes,
        uint* elements);

    void SetDataMembers(const gmlFaceGI* this_face,
        const gslPoint& face_pt,
        const uint num_nodes,
        const uint num_elem,
        uint* nodes,
        uint* elements);

    void SetFaceCodes(qint8* codes,
        const uint number);

    // applicable only for domain face
    void UpdateNodesFromElements(const mshMesh* mesh);

    // set the _nodes_ind and the _elements_ind from a given mesh2D.
    // Note that face_codes are not set since object is set from a given
    // 2D mesh. 
    void SetFromMesh2D(const mshMesh2D* mesh);

    // set a single field of the array _face_code
    void SetElementFace(const qint8 code, const uint pos);

    void SetGFace(const gmlFaceGI*);
    void SetGCell(const gmlCellGI*);
    void SetGCell(const gmlCellGI*, const gslPoint& cell_pt);
    void SetDFType(const mshDFMeshType mt);
    void SetBndrSeeds(const uint, const uint, const uint, const uint);
    void SetFaceCodes(const qint8);
    void SetBoundary(bool flag);
    void SetPreview(bool flag);
    void SetElemGeomSense(bool flag) { elemGeomSense = flag; }

    // set the type of the region and the seed along the sides of the region
    // that this Discrete Face is related to.
    void SetClassification(
        const uint n0,
        const uint n1,
        const uint n2,
        const uint n3);

    // update the discrete entities using the descriptors and the given feature
    bool Update(ftrFeatureList* fl, uint id);
    // This update does something similar to the one above, but passing in already
    // validated ids, improves performance to find the cells specifically
    bool Update(ftrFeatureList* fl, uint id, omiBlkBitVect& validFaces, omiBlkBitVect& validCells);

    bool UpdateBackPointer();
    void SetGCellToVTChild();

    virtual void AddElement(uint elem_id);
    virtual void AddElements(const cowListInt& elem_ids);

    virtual void RemoveElement(uint elem_id);
    virtual void RemoveElements(const cowListInt& elem_ids);

    virtual void RemoveAndRewireElemIds(const cowListInt& map);
    virtual void RemoveAndRewireNodeIds(const cowListInt& map);

    virtual void UpdateIdFromPtr();

    virtual uint GetGcId() const { return gFaceId; }

    void UpdateNodeIdsFromElemSide(mshMesh* mesh);

    // Access Methods

    const gmlFaceGI* GFace() const;
    const gmlCellGI* GCell() const;
    const qint8* FaceCodes() const { return faceCodes; }
    qint8* FaceCodesNonConst() { return faceCodes; }
    const qint8* GetCodes() const;
    bool Boundary() const { return boundary; }
    mshDFMeshType DFType() const { return dFType; }
    void GetBndrSeeds(uint&, uint&, uint&, uint&) const;
    uint GFaceId() const { return gFaceId; }
    uint GCellId() const { return gCellId; }
    void GetCellPoint(gslPoint& cell_pt) const;
    bool ElemGeomSense() const { return elemGeomSense; }
    bool Preview() const { return preview; }

    void GetElemFaceList(bmeFEMFaceList& flist) const;

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
    mshDiscreteFace* DeepCopy() const;
protected:

private:


    // the face of the geometry associated with the discrete entity
    const gmlFaceGI* gFace;
    uint gFaceId;

    // the cell this DiscreteCell bounds. This is to support internal Discrete
    // faces. If boundary is false then the gCell is NULL
    const gmlCellGI* gCell;
    uint gCellId;

    gslPoint _cellPoint; // used for cae conversion

    // Array of elements face codes along the gmlFaceGI. The size of the array 
    // is the same as the size of the array _elements_ind.
    qint8* faceCodes;

    // TRUE if the face is a boundary of the GM. FALSE if the face
    // is a region of a GM. 
    bool boundary;

    // Flag if the mesh on this face is a preview mesh (2D shell).
    // In this case, boundary should be true and the cell should be set
    // as if it really was a 3D mesh.
    bool preview;

    // flag whether the element orientations is the same as the direction as the
    // face normal. It is only applicable if boundary = false
    bool elemGeomSense;

    // number of elements along each side of the Discrete Face
    uint n0, n1, n2, n3;

    mshDFMeshType dFType;

    void SetCellPoint();

    void SetNodeOnElemSideHex(const int* elem_connect,
        const uint num_nodes_per_elem,
        qint8 face_code,
        bmeFEMNodeList& nlist);

    void SetNodeOnElemSideWedge(const int* elem_connect,
        const uint num_nodes_per_elem,
        qint8 face_code,
        bmeFEMNodeList& nlist);

    void SetNodeOnElemSideTet(const int* elem_connect,
        const uint num_nodes_per_elem,
        qint8 face_code,
        bmeFEMNodeList& nlist);

public:

    // Messaging/Database interface
    mshDiscreteFace(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
    clsUid m_FaceCodesClsUid;
};

typedef omuPrimEnum<mshDFMeshType, 1> mshDFMeshTypeConst;

#endif  // #ifdef mshDiscreteFace_h