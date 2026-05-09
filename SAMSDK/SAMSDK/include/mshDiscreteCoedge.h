/* -*- mode: c++ -*- */
#ifndef mshDiscreteCoedge_h
#define mshDiscreteCoedge_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//


// Begin local includes


#include <typTypeTag.h>
#include <cowListUint.h>
#include <gmlICoedge.h>
#include <mshDiscreteEntity.h>
#include <bmeFEMConnect.h>
#include <clsUid.h>

//
// Constants
//

//
// Forward declerations
//
class gmlCoedgeGI;
class bmeElementData;
class bmeNodeData;
class mshNodeData;
class mshMesh;
class gmlCoedgeGI;
class geuEdgeDescriptor;
class ftrFeature;
class gslPoint;
class gmeMesh;
class mshDiscreteFaceArray;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;
class bmeFEMEdgeList;
class bmeFEMElemList;

//
// Class definition
//

class mshDiscreteCoedge : public mshDiscreteEntity
{
public:

    // Constructors, Destructor

    mshDiscreteCoedge(const bool is_boundary = true);

    mshDiscreteCoedge(const gmlCoedgeGI* coedge,
        const bool is_boundary = true);

    mshDiscreteCoedge(const gmlCoedgeGI* coedge,
        const gslPoint& edge_pt,
        const bool is_boundary = true);

    // the following constructor assumes that the coedge is 
    // a boundary of a meshed region.
    mshDiscreteCoedge(
        const gmlCoedgeGI* coedge,
        const uint number_of_nodes,
        const uint number_of_elements,
        const uint* nodes,
        const uint* elements,
        const qint8* edge_codes,
        const bool same_orientation = true);

    // the following constructor assumes that the coedge is 
    // a domain region.
    mshDiscreteCoedge(
        const gmlCoedgeGI* coedge,
        const uint number_of_nodes,
        const uint number_of_elements,
        const uint* nodes,
        const uint* elements,
        const bool same_orientation = true);

    mshDiscreteCoedge(const mshDiscreteCoedge&);

    // constructor that creates an new discrete coedge from two
    // connected discrete coedges. 
    mshDiscreteCoedge(
        const gmlCoedgeGI*,
        const mshDiscreteCoedge&,
        const mshDiscreteCoedge&);

    ~mshDiscreteCoedge();

    // Operators 

    mshDiscreteCoedge& operator=(const mshDiscreteCoedge&);
    bool operator==(const mshDiscreteCoedge&) const;
    bool operator!=(const mshDiscreteCoedge&) const;

    // Member functions

    void Print() const;

    // The following Set methods apply a shallow copies - only pointers 
    // are copied. 
    void SetDataMembers(
        const gmlCoedgeGI* coedge,
        const uint num_nodes,
        const uint num_elem,
        uint* nodes,
        uint* elements,
        qint8* codes);

    void SetDataMembers(
        const gmlCoedgeGI* coedge,
        const gslPoint& edge_pt,
        const uint num_nodes,
        const uint num_elem,
        uint* nodes,
        uint* elements,
        qint8* codes);

    void SetDataMembers(
        const uint num_nodes,
        const uint num_elem,
        uint* nodes,
        uint* elements,
        qint8* codes,
        bool same_orientaion);

    void SetDataMembers(
        const uint num_nodes,
        const uint num_elem,
        uint* nodes,
        uint* elements,
        qint8* codes);

    void SetDataMembers(
        const uint num_nodes,
        const uint num_elem,
        uint* nodes,
        uint* elements);

    // we need to retest the order of the nodes
    virtual void SetManualCreation(bool tf) { manuallyCreated = tf; orderedSet = false; }

    // The next Set methods apply a shallow copy. Only pointers are copied.
    void SetEdgeCodes(qint8* codes);

    // invert the orientation of the discrete coedge
    void InvertOrientation();

    // invert the order of the nodes along the edge
    void InvertNodesOrientation();

    // invert the order of all elements along coedge
    void InvertElementsOrientation();

    // Remove the last node 
    void RemoveEndNode(uint end_node_id);

    // Add a node (and element) to the start or the end 
    void AddEndNode(uint end_node_id,
        uint new_node,
        uint new_elem,
        uint new_code);

    // Move a node (and element) to the start or the end 
    void RotateEndNode(uint end_node_id,
        uint new_end_node);

    void SetGCoedge(const gmlCoedgeGI*);
    void SetBoundary(bool flag);
    void SetElemGeomSense(bool flag) { elemGeomSense = flag; }

    // update the discrete entities using the descriptors and the given feature
    bool Update(ftrFeatureList* fl, uint id);
    virtual void UpdateIdFromPtr();

    virtual uint GetGcId() const { return gCoedgeId; }

    virtual void RemoveNode(uint node_id);

    // Edge codes need to be revealuated!
    virtual void AddNode(uint node_id);

    bool UpdateDce(ftrFeatureList* fl, uint id, const bmeNodeData& nodes);
    void UpdateOrientation(const bmeNodeData& nodes);

    bool UpdateBackPointer();

    // verify the discrete coedge
    bool Verify(const mshNodeData* nodes,
        const bmeElementData*) const;

    // invert the edge codes of all elements as a result of inverting
    // the orientation of the elements
    void InvertEdgeCodes(const bmeElementData& elements);
    void InvertEdgeCodes(const bmeElementData& elements,
        bool* invert_elem_id);

    //   Compute the edge codes from the elements and node indices.
    qint8* EvaluateEdgeCodes(const bmeElementData& elements) const;
    qint8* EvaluateEdgeCodes(const bmeElementData& elements,
        qint8* edge_codes) const;


    // Nodes are valid, elements and edge codes are not. 
    // Restrictions on usage. 
    bool RecomputeFromNodes(mshMesh*);
    bool RecomputeFromNodes(mshMesh*, const bmeFEMElemList& use_elems);

    void ResetEdgeCode(mshMesh* mesh,
        const uint edge_index,
        const uint elem_id,
        const uint node1,
        const uint node2);

    void GetElemEdgeList(const mshMesh* the_mesh,
        bmeFEMEdgeList* edge_list) const;

    virtual void RemoveAndRewireNodeIds(const cowListInt& map);

    virtual void RemoveAndRewireElemIds(const cowListInt& map);


    // Access Methods

    const qint8* EdgeCodes() const { return edgeCodes; }
    qint8* EdgeCodesNonConst() { return edgeCodes; }
    const qint8* GetCodes() const;
    bool Boundary() const { return boundary; }
    const gmlCoedgeGI* GCoedge() const;
    bool ElemGeomSense() const { return elemGeomSense; }

    // Client is responsible for deleting the array!
    double* BuildNodeParamArray(const gmeMesh* the_mesh,
        bool copy_midside_nodes) const;

    double* BuildNodeParamArrayFirstOrder(const mshMesh* the_mesh) const;

    double* BuildNodePositions(const bmeNodeData& node_data,
        bool use_curve_parametrization) const;

    void UpdateCoedge(const mshDiscreteFaceArray* dfl);

    void DeriveIntProSeedsFromMesh(const bmeNodeData& nodes) const;

    void BuildDiscreteCoedge(const bmeFEMEdgeList& edge_list);

    void ResetEdgeCodes(const bmeElementData& elements);
    bool Ordered() const { return ordered; }
    bool OrderedSet() const { return orderedSet; }

    bool IsOrdered(const mshMesh* mesh);
    void InitIsOrdered();
    void SetOrdered(bool flag) { ordered = flag; orderedSet = true; }


    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
    mshDiscreteCoedge* DeepCopy() const;


protected:

    // the associated coedge
    const gmlCoedgeGI* gCoedge;
    uint gCoedgeId;

    // Array of elements edge codes along the coedge. The size of the array 
    // is the same as the size of the array elements Indices.
    qint8* edgeCodes;

    // true if the coedge is a boundary of the GM. false if the coedge
    // is a region of a GM. 
    bool boundary;

    // flag whether the element orientations is the same as the direction of the 
    // curve. It is only applicable if boundary = false
    bool elemGeomSense;

    // if the user create the discrete coedge manually then we may 
    // not be able to order the nodes and the elements along the coedge. 
    // Without our regular convention we cannot merge, change order, etc.
    mutable bool ordered;
    mutable bool orderedSet;

private:



    void MergeData(const uint* nodes1,
        const uint* elements1,
        const qint8* codes1,
        const uint num_nodes1,
        const uint num_elem1,
        const bool same_orientation1,
        const uint* nodes2,
        const uint* elements2,
        const qint8* codes2,
        const uint num_nodes2,
        const uint num_elem2,
        const bool same_orientation2);

    qint8 GetTetEdgeCode(const int* elem_conectivity,
        uint node1,
        uint node2) const;
    qint8 GetWedgeEdgeCode(const int* elem_conectivity,
        uint node1,
        uint node2) const;
    qint8 GetHexEdgeCode(const int* elem_conectivity,
        uint node1,
        uint node2) const;
    qint8 GetTriEdgeCode(const int* elem_conectivity,
        uint node1,
        uint node2) const;
    qint8 GetQuadEdgeCode(const int* elem_conectivity,
        uint node1,
        uint node2) const;

    qint8 InvertEdgeCodeQuad(qint8 old_code);
    qint8 InvertEdgeCodeTri(qint8 old_code);
    bool GetElemIdFromNodes(const uint, const uint, const mshMesh*, uint&);
    bool GetElemIdFromNodes(const uint, const uint, const mshMesh*,
        const bmeFEMElemList& use_elems, uint&);

    void ResetEdgeCodeTri(const int* connect,
        const uint node1,
        const uint node2,
        const uint edge_index);
    void ResetEdgeCodeQuad(const int* connect,
        const uint node1,
        const uint node2,
        const uint edge_index);
    void ResetEdgeCodePrism(const int* connect,
        const uint node1,
        const uint node2,
        const uint edge_index);
    void ResetEdgeCodeHex(const int* connect,
        const uint node1,
        const uint node2,
        const uint edge_index);

    void BuildNodeIds(const bmeFEMEdgeList& edge_list);
    void BuildElementIds(const bmeFEMEdgeList& edge_list);

public:

    // Messaging/Database interface
    mshDiscreteCoedge(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
    clsUid m_EdgeCodesClsUid;
};

#endif  // #ifdef mshDiscreteCoedge_h