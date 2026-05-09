/* -*- mode: c++ -*- */

// Begin Local Includes
//

#include <gdyCompositeHitSet.h>
#include <gmeSymConst.h>
#include <gmeTypes.h>
#include <bdoTheory.h>
#include <cowListInt.h>
#include <BasicConstants.h>

#ifdef SAM_FOR_GCH
#include <climits>
#endif

//
// SECTION: Forward Declarations
//

class bmeMesh;
class bmeElementClass;
class bmeElementData;
class bmeFEMElemList;
class bmgHitRecord;
class ftrFeatureList;
struct ElementFaceEdge;
class gslPoint;
class gslMatrix;
class dtuDatumCsys;

//
// Class definitions
//
class gmeMeshEditor
{
public:


    // Constructors, Destructor
    gmeMeshEditor(ftrFeatureList* flist);
    ~gmeMeshEditor();

    // Member functions

    // Add an element based on a selection of nodes and a geometric type
    uint CreateElement(
        bmeMesh* mesh, 
        const gmeElementTypeConst elemType,
        const cowListInt& nodes,
        const int inst_id,
        const int label = -INT_MAX,
        bool orphan_mesh = true,
        int host_class_index = -1,
        bool check_unique_labels = true
    );

    uint CreateElements(
        bmeMesh* mesh,
        const gmeElementTypeConst elemType,
        const cowListInt& nodes,
        const cowListInt& labels,
        const int inst_id,
        bool orphan_mesh = true,
        int host_class_index = -1,
        bool check_unique_labels = true
    );

    // This is used to get any unambiguous coords and "as is" (ambiguous)
    // flags for the three coords.  For setting up the edit nodes key-in step.
    int GetCoordSummary(const gdyCompositeHitSet& hits, gslPoint& xyz,
        gslPoint& minVals, gslPoint& maxVals, int& asIsBits,
        int& ndim, const gslMatrix*, const dtuDatumCsys* local_csys = 0);

    // retreive those nodes that will becom unreferenced once the nodes
    // in node_list with the associated elements will be deleted
    // returns the number of unreferenced nodes
    int GetUnreferencedNodesAfterNodeDeletion(const gdyCompositeHitSet& node_list,
        gdyCompositeHitSet& unreferenced_nodes);


    bool ShellsHaveConsistentNormals(const bmeFEMElemList* elem_list,
        bmeFEMElemList& inconsistent_elems);

    // flip shell element normals
    uint FlipElementsWithNegativeZ(bmeMesh*);
    uint FlipElements(const gdyCompositeHitSet* hit_array,
        gmeFlipType method);
    uint FlipElements(const gdyCompositeHitSet* hit_array,
        const bmgHitRecord* refElemHit,
        gmeFlipType method);

    // check if there are any flippable elements
    // or any 2D flippable elements (if the default bool check2DElementsOnly = false is overridden)
    bool AnyElementFlippable(bool axi_symmetric,
        gmeFlipType method,
        bool check2DElementsOnly = false
    ) const;

    bool AllElementsFlippable(const gdyCompositeHitSet* hits,
        bool axi_symmetric,
        gmeFlipType method) const;

    bool ElementFlippable(const bmgHitRecord* bmgHit,
        bool axi_symmetric,
        gmeFlipType method) const;

    bool ElementFlippable(const bmeElementClass& elemClass,
        bool axi_symmetric,
        gmeFlipType method) const;

    bool IsElement2D(const bmgHitRecord* hit) const;
    bool AllElements2D(const gdyCompositeHitSet* hits) const;

    bool UnreachableFlipElementsFlag() const {
        return _unreachableFlipElementsFlag;
    }

    void  CollapseMeshEdgePrecursor(const bmgHitRecord* edge_hit, uint free_node_id,
        uint fixed_node_id, bool collapse_to_midpt,
        bool reverse_location, bool mesh_is_native,
        cowListInt& quad_elems_to_collapse,
        cowListInt& tri_elems_to_collapse,
        cowListInt& nodes_to_delete,
        cowListInt& nodes_moved);
    void CollapseMeshEdge(const bmgHitRecord* edge_hit,
        uint free_node_id,
        uint fixed_node_id,
        bool mesh_is_native,
        const cowListInt& quad_elems_to_collapse,
        const cowListInt& tri_elems_to_collapse,
        const cowListInt& tri_class_ids,
        const cowListInt& host_face_ids);

    void  GetOptimumQuadDiagonalNodes(const bmgHitRecord* elem_hit,
        uint& node1_id, uint& node2_id,
        uint& connect1_id, uint& connect2_id);

    uint GetBestSplitNode(const bmeMesh* bmemesh, uint node1_id,
        uint node2_id, int elem_id, bool elem_is_tri,
        const gslPoint&);

    bool GetShellEdgeMidsideNode(const bmgHitRecord* edge_hit, uint node1_id,
        uint node2_id, uint&);

    bool GetShellEdgeMidsideNode(const bmeMesh* mesh, const bmgHitRecord* edge_hit, uint node1_id,
        uint node2_id, uint&);

    void GetMidsideNodesOfShellElem(uint elem_id, int inst_id,
        cowListInt& midside_nodes);

    void SplitElementsAroundEdge(const bmgHitRecord* edge_hit, uint node1_id,
        uint node2_id, bool orphan_mesh,
        const cowListInt& new_nodes,
        const cowListInt& host_tri_classes,
        const gslPoint& split_pt);

    void SplitElementsAroundEdge(const bmeMesh* mesh, const bmgHitRecord* edge_hit, uint node1_id,
        uint node2_id, bool orphan_mesh, bool so_elements_present, bool split_pocketed_elems,
        int mid_node_gc_id, const cowListInt& new_nodes,
        const cowListInt& host_tri_classes, const cowListInt& host_face_ids,
        const gslPoint& split_pt);

    void CreateQuadToReplaceTris(uint elem1_id, uint elem2_id, int inst_id,
        bool orphan_mesh, int host_quad_class_index);

    void  SwapDiagonal(const bmgHitRecord* edge_hit, uint diag_node1,
        uint diag_node2, cowListInt& corner_nodes,
        uint& elem_id, int& mid_node_id);

    void GetQuadNodesBoundingMergedTris(uint elem1_id, uint elem2_id,
        int inst_id,
        cowListInt& quad_nodes,
        cowListInt& nodes_deleted);

    bool TrisHaveInconsistentNormals(uint elem1_id, uint elem2_id,
        int inst_id);

    bool GetTriAdjacencyInfo(uint elem1_id, uint elem2_id, int inst_id,
        uint& adj_side_elem1, uint& adj_side_elem2);

    void GetQuadsAndTrisAroundEdge(const bmgHitRecord* edge_hit, uint
        free_node_id, uint fixed_node_id,
        cowListInt& quads_around_edge,
        cowListInt& tris_around_edge);

    bool Has2DElementsNormalZAxis(const gdyCompositeHitSet* hits) const;
    bool Element2DNormalZAxis(const  bmgHitRecord* hit) const;

    // Build an element class just like the given element class
    // using the given connectivity.
    bmeElementClass* CreateElemClass(const bmeElementClass& refClass,
        const cowListInt& connect,
        const cowListInt& elemLabels) const;

    // Build an element class using the given type and connectivity
    bmeElementClass* CreateDefaultClass(uint instId,
        gmeElementTypeConst typ,
        const cowListInt& connect,
        const cowListInt& elemLabels) const;

    // gives a default element type based on the model theory
    static QString GetDefaultElementType(const gmeElementTypeConst elemType,
        const bdoTheory& theory);

    static int GetNumberOfNodes(const gmeElementTypeConst elemType);

    static int GetMostPopularClassIndex(
        const bmeMesh*,
        const gmeElementTypeConst,
        bool,
        bool
    );

    void SetRefMesh(bmeMesh* mesh) { _refMesh = mesh; }

    QString _errorString; // 0, 0; 8, 1

protected:

    bool GetMidNodeOfQuadSide(uint, uint, const int*, uint&) const;
    bool GetMidNodeOfTriSide(uint, uint, const int*, uint&) const;
    void AssignElementType(const cowListInt& elem_ids, int inst_id);
    void CollapseQuads(uint free_node_id, uint fixed_node_id,
        const cowListInt&, uint inst_id, bool,
        const cowListInt&, const cowListInt&);

    void FindFreeNodesToDelete(uint free_node_id, uint fixed_node_id,
        int inst_id,
        const cowListInt& quad_elems_to_collapse,
        const cowListInt& tri_elems_to_collapse,
        cowListInt& nodes_to_delete);
    void AverageNodeLocations(uint free_node_id, uint fixed_node_id);
    void MoveFreeNode(uint free_node_id, uint fixed_node_id);

    void MoveMidSideNodes(const bmgHitRecord* edge_hit,
        uint free_node_id, uint fixed_node_id,
        bool collapse_to_midpt,
        const cowListInt& nodes_to_delete,
        cowListInt& moved_nodes);

    uint GetOppNodeId(uint ref_node_id, uint side_index,
        const int* elem_connect, uint num_nodes_per_elem);

    void QueueEdgesAroundNode(uint q_node_id, uint& num_radial_comps,
        ElementFaceEdge* radial_indexed_comps,
        const bmeElementClass** radial_classes);

    void DetatchMeshFromFreeNodes(const bmgHitRecord* edge_hit, uint free_node_id,
        uint fixed_node_id,
        const cowListInt& quad_elems_to_collapse,
        const cowListInt& tri_elems_to_collapse);

    void GetFreeAndFixedMidSideNodes(uint free_node_id, uint fixed_node_id,
        const cowListInt& tri_elems_to_collapse,
        cowListInt& free_mid_side_nodes,
        cowListInt& fixed_mid_side_nodes
    );

    void RotateTriConnectivity(cowListInt& conn, bool second_order);

    static QString GetDefaultLineType(bdoTheory theory, const int order);
    static QString GetDefaultQuadType(bdoTheory theory, const int order);
    static QString GetDefaultTriType(bdoTheory theory, const int order);
    static QString GetDefaultHexType(bdoTheory theory, const int order);
    static QString GetDefaultTetType(bdoTheory theory, const int order);
    static QString GetDefaultWedgeType(bdoTheory theory, const int order);

    ftrFeatureList* _feature_list; // 16, 2
    gdyCompositeHitSet  _selection_list; // 24


private:

    bool SplitQuadAtStart(uint max_ang_node_id, uint node1_id,
        const int* this_elem_connect);

    uint SplitElementAtNode(uint elem_id, uint node1_id, uint node2_id,
        const cowListInt& new_node_ids, int inst_id, bool elem_is_tri,
        bool orphan_mesh, int host_tri_class, const gslPoint& edge_split_pt);

    uint SplitElementAtNode(bmeMesh* mesh, uint elem_id, uint node1_id, uint node2_id,
        const cowListInt& new_node_ids, int inst_id, bool elem_is_tri, bool so_element,
        bool orphan_mesh, int host_tri_class, const gslPoint& edge_split_pt, bool split_pocketed_elems);

    bool ElemOrientedWrtEdge(const int* this_elem_connect, gmeElementTypeConst elem_shape_type,
        uint node1_id, uint node2_id);

    uint GetInconsistentShellElems(const bmeFEMElemList& selectedElems,
        uint refElemId,
        bool confine_search_to_domain,
        bmeFEMElemList& visitedBits,
        bmeFEMElemList& results) const;

    uint NextMidNodeId(uint node1_id, uint node2_id,
        const int* this_elem_connect,
        gmeElementTypeConst elem_shape_type);
    uint PreviousMidNodeId(uint node1_id, uint node2_id,
        const int* this_elem_connect,
        gmeElementTypeConst elem_shape_type);

    uint NextQuadCornerNode(uint this_node, const int* elem_connect) const;
    uint PrevQuadCornerNode(uint this_node, const int* elem_connect) const;

    /// following methods have been copied from mes_Utils to avoid dependencies
    bmeMesh* GetMesh(ftrFeatureList& flist, int instId);
    void SetMesh(ftrFeatureList& flist, int instId, bmeMesh* mesh);

    bmeMesh* _refMesh; // 88, 11
    bool _unreachableFlipElementsFlag; // 96

    bool Element2DNormalZAxis(const bmeMesh* mesh, const uint elem_id) const;

	cowListInt getIntersectNodes(int nodeIndex1, int nodeIndex2, double intersectTolerance);
};