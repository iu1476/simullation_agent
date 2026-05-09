/* -*- mode: c++ -*- */
#ifndef SAMMeshEditWork_h
#define SAMMeshEditWork_h
// Begin Local Includes
//
//#include <prtFReMesh.h>
#include <rgnFUtils.h>
#include <gmeMeshModifier.h>
#include <gmeSymConst.h>
#include <gmeTypes.h>
/* todo
#include <brpNodeGcRelation.h>
*/
#include <gdyCompositeHitSet.h>
#include <cowListInt.h>
#include <cowListUint.h>
#include <cowList.h>
#include <cow2DArrayInt.h>
#include <cowListFloat.h>
#include <cowMapInt2Float.h>
#include <g3dColor.h>
/* todo
#include <edtKMeshEditToolset.h>
#include <gmlCompType.h>
*/
#include <shpTypes.h>
#include <BasicConstants.h>

//
// SECTION: Forward Declarations
//
class ftrFeatureList;
class gslPoint;
class dtuDatumCsys;
class ftrPrimaryObject;
class bmeNodeData;
class bmgHitRecord;
class bmeMesh;
class utiCoordCont3D;

//
// Class definitions
//
class SAMMeshEditWork 
{
public:

    // Constructors, Destructor
    SAMMeshEditWork(ftrFeatureList* flist);
    ~SAMMeshEditWork();

    // Member functions

        // builds up the _selection_list member of the class from
        // the HitRecords stored in selection. The hits are sorted out
        // according to their type and inst_id.
    bool BuildScopedSelections(const gdyCompositeHitSet* selection, rgnCSetType entity_type);

    void DeleteNodesWithAssociatedElements(const ftrPrimaryObject* primary_obj,
        bool delete_unref_nodes, bool wrapper = true);

    // delete elements according to the content of _selection_list
    void DeleteElements(const ftrPrimaryObject* primary_obj, bool del_unref_nodes, bool wrapper = true);

    void DeleteElementsInternal(const ftrPrimaryObject* primary_obj,
        gmeMesh* mesh, gdyCompositeHit* sel,
        bool del_nodes,
        bool update_disc_ents = false);

    void RefineElements(const ftrPrimaryObject* primary_obj, double mesh_size);

    void MirrorElements(const ftrPrimaryObject* primary_obj, const gslPoint& pnt, const gslVector& dir, cowListInt& NodeIds);

	void TranslateElements(const ftrPrimaryObject* primary_obj, 
		const gslVector& dir, 
		bool type, 
		int copyTimes,
		cowListInt& NodeIds, 
		double merging_tol, 
		bool merge
	);
    
	void RotateElements(const ftrPrimaryObject* primary_obj,
		bool type,
		const gslVector& rotateAxisVector,
		double angle,
		int copyTimes,
		cowListInt& NodeIds,
		double merging_tol,
		bool merge
	);

	int CreateElement(const ftrPrimaryObject* primary_obj,
        const gmeElementTypeConst elemType,
        const cowListInt& nodes,
        const int inst_id,
		bool orphan_mesh,
        const int label = -INT_MAX
		);

	int SAMMeshEditWork::Polyline(const ftrPrimaryObject* primary_obj,
		const cowListInt& nodes,
		const int inst_id,
		bool insertNodes,
		int& labels
	);

    int CreateElements(const ftrPrimaryObject* primary_obj,
        const gmeElementTypeConst elemType,
        const cowListInt& nodeLabels,
        bool intersectNodes,
        double intersectTolerance,
        const int elementLabel = -INT_MAX);

	int CreateElements(
		const ftrPrimaryObject* primary_obj,
		const gmeElementTypeConst elemType,
		const cowListInt& nodes,
		const int inst_id,
		const cowListInt& labels
	);

    double pointDistance(gslPoint & point1, gslPoint & point2);
    QVector<int> getIntersectNodeIds(bmeNodeData& nodeData, int label1, int label2, double intersectTolerance);
    int createIntersectingNode(bmeNodeData& nodeData, int id1, int id2, int id3, int id4, gslPoint& point, double intersectTolerance = 0.0009144);

    int TranslateElements(const ftrPrimaryObject* primary_obj, const cowListInt& nodeIds,
        bool copy, gslPoint& xyz, int numberOfTimes);

    int RotateElements(const ftrPrimaryObject* primary_obj, /*const cowListInt& nodeIds,*/ 
        bool copy, int axis, gslPoint& point1, gslPoint& point2, double angle, int numberOfTimes);
    gslPoint* rotateAlongVector(gslPoint & point, gslPoint & point1, gslPoint & point2, double angle);
    gslPoint translateOnePoint(gslPoint & point, gslPoint & distance);
	
	void WrapMesh(const ftrPrimaryObject* primary_obj, double radius);

    int MoveNodes(const ftrPrimaryObject* primary_obj,
        gdyCompositeHitSet& hits, utiCoordCont3D& coords,
        bool offsets[3], const dtuDatumCsys* local_csys,
        const gslMatrix* tf, bool project_to_geom,
        int& num_movable_nodes, bool& geom_proj_failed);

	int MoveNodes(const ftrPrimaryObject* primary_obj,cowListInt nodeIds);

    int CreateNodes(const ftrPrimaryObject* primary_obj,
        gslPoint&xyz, int numberOfCopies, gslPoint&dxyz, bool mergeDuplicateNodes, double mergingTolerance);

	int intersectionNodes(const ftrPrimaryObject* primary_obj,
		gslPoint& p1, gslPoint& p2, gslPoint& p3, gslPoint& p4);

	int midNodes(const ftrPrimaryObject* primary_obj,
		cowListInt &nodeIds);

	int TranslateNodes(const ftrPrimaryObject* primary_obj,
        bool copy, gslPoint& xyz, int numberOfTimes);

	int RotateNodes(const ftrPrimaryObject* primary_obj,
		bool copy, gslPoint& xyz1, gslPoint& xyz2, double angle, int numberOfTimes);

	int editNodes(ftrPrimaryObject * primary_obj, 
		int nodeId, gslPoint & xyz);

    void GetMovedNodePos(const bmeNodeData& node_data, uint ndim,
        uint node_id, const gslPoint& xyz,
        bool offsets[3], const dtuDatumCsys* local_csys,
        const gslMatrix* tf,
        double& x_double, double& y_double, double& z_double);

    int CreateNode(const ftrPrimaryObject* primary_obj,
        int inst_id, const gslPoint& xyz,
        int user_label = -INT_MAX);

    void MergeNodes(const ftrPrimaryObject* primary_obj,
        const gdyCompositeHitSet* selections,
        const double merging_tol,
        bool remove_duplicate_elem,
        bool keepHighLabel = false);

	void MergeNodes(const ftrPrimaryObject* primary_obj,
		cowListInt& node_ids,
		const double merging_tol,
		bool remove_duplicate_elem,
		bool keepHighLabel = false);

    void MergeNodes(const ftrPrimaryObject* primary_obj,
        const uint node1,
        const uint node2,
        const uint inst_id,
        bool remove_duplicate_elem,
        bool keepHighLabel = false);

    void PreviewMergeNodes(const ftrPrimaryObject* primary_obj,
        const gdyCompositeHitSet* selections,
        const double merging_tol,
        bool remove_duplicate_elem,
        bool keepHighLabels);

    void OrientElements(const ftrPrimaryObject* primary_obj,
        const gdyCompositeHitSet* selections,
        const bmgHitRecord* ref_hit) const;

    void SplitEdge(ftrPrimaryObject* primary_obj, const bmgHitRecord* edge_hit,
        bool split_at_mid_pt, double split_param);

    void GenerateMeshByOffset(const ftrPrimaryObject* primary_obj,
        const gdyCompositeHitSet* selections,
        double thickness, int num_layers, gmeOffsetType offset_type,
        gmeOffsetOrient offset_orient, double init_offset,
        bool share_nodes, bool del_base_elems, bool transfer_surf_def,
        bool const_thickness_corners, bool internal_surf);

    bool EdgeCollapseDeletesMesh(const bmgHitRecord*);
    bool EdgeBoundsTriQuadOnly(const bmgHitRecord*, bool& incompatible_edge);

    bool EdgeSharedByTriPair(const bmgHitRecord*, bool& incompatible_edge);
    bool EdgeSwapViolatesTopology(const ftrPrimaryObject* primary_obj, const bmgHitRecord*);

    bool EdgeCollapseViolatesTopology(const ftrPrimaryObject* primary_obj, const bmgHitRecord*);
    bool TriMergeViolatesTopology(const ftrPrimaryObject* primary_obj, const bmgHitRecord*, const bmgHitRecord*);
    bool TriMergeInconsistentNormals(const ftrPrimaryObject* primary_obj, const bmgHitRecord*, const bmgHitRecord*);
    bool DiagSwapInconsistentNormals(const ftrPrimaryObject* primary_obj, const bmgHitRecord*);

    bool DefaultCollapseSenseIsFlipped(const ftrPrimaryObject* primary_obj, const bmgHitRecord*, bool);

    bool EdgeCollapseNoElemType(const ftrPrimaryObject*, const bmgHitRecord*);
    bool HostHasValidTriElemType(const ftrPrimaryObject*, const bmgHitRecord*);
    bool HostHasValidQuadElemType(const ftrPrimaryObject*, const bmgHitRecord*);
    bool IsPreviewElement(const ftrPrimaryObject*, const bmgHitRecord*);
    bool IsTetPreviewElement(const ftrPrimaryObject*, const bmgHitRecord*);

    bool CollapseMeshEdge(ftrPrimaryObject*, const bmgHitRecord*, bool, bool);
    void SwapDiagonal(ftrPrimaryObject*, const bmgHitRecord*);

    void SplitQuad(ftrPrimaryObject* primary_obj, uint instId,
        const bmeFEMElemList& elemList);
    void MergeTris(ftrPrimaryObject* primary_obj,
        const gdyCompositeHitSet* elem_hit);
    void GetQuadDiagonalNodes(const ftrPrimaryObject*,
        const bmgHitRecord* elem_hit,
        uint&, uint&);
    bool TriElemsAreAdjacentPair(const ftrPrimaryObject*,
        const bmgHitRecord*,
        const bmgHitRecord*);

    shpPrimitiveEnum GetElemShape(const ftrPrimaryObject* primary_obj, const bmgHitRecord* elem_hit);

    bool ElemHitIsAQuad(const ftrPrimaryObject* primary_obj, const bmgHitRecord* elem_hit);
    bool ElemHitIsAGasket(const ftrPrimaryObject* primary_obj, const bmgHitRecord* elem_hit);
    bool ElemHitIsASkin(const ftrPrimaryObject* primary_obj, const bmgHitRecord* elem_hit);

    gslPoint* GetNodePositions(const ftrPrimaryObject* primary_obj,
        gdyCompositeHitSet& hitset,
        const dtuDatumCsys* local_csys,
        uint& num_nodes);
    bool EdgeSplitTooCloseToEndPoints(const bmgHitRecord* edge_hit);

    gslPoint* GetElemEdgeSplits(const bmgHitRecord*,
        bool split_at_pick_pt, uint& num_points);

    void ProjectSelectPointToMeshEdge(const bmgHitRecord*,
        gslPoint&, double& normalized_param);

    // Check whether the hit include mid-side nodes
    bool HasMidSideNodes(const gdyCompositeHitSet& hits);

    void GetMidSideNodesAroundNodes(const gdyCompositeHitSet& hits,
        gdyCompositeHitSet& mid_node_hits);

    // adjust the position of mid side nodes that radiates from the given nodes
    void AdjustMidSideNodes(const gdyCompositeHitSet& hits,
        const double param);

    int GetMoveNodesCoords(const ftrPrimaryObject* primary_obj,
        uint instanceId,
        const cowListUint& nodeIds,
        utiCoordCont3D& newCoords,
        bool project_to_geom,
        bool& geom_proj_failed) const;

    bool UpdateMovedNodeCoords(const ftrPrimaryObject* primary_obj,
        uint instanceId,
        const cowListUint& nodeIds,
        utiCoordCont3D& newCoords,
        bool node_edit_op) const;

    void RenumberNodesOrElements(bmeMesh* mesh, int instId,
        const gdyCompositeHitSet& hit_set,
        const cowListInt& Ids,
        bool all, bool ordered,
        int start, int increment, int offset,
        bool entity_is_node, bool method_is_renumbering);

	int createRectangleMesh(const ftrPrimaryObject* primary_obj,
		double width,
		double length,
		int widthScale,
		int lengthScale,
		bool isAcousticField);

	//int createCylinder(const ftrPrimaryObject* primary_obj);

	//int createSphere(const ftrPrimaryObject* primary_obj);

	//int createStiffenedPlate(const ftrPrimaryObject* primary_obj);

	//int createCuboid(const ftrPrimaryObject* primary_obj);

	//int createChief(const ftrPrimaryObject* primary_obj);

	struct Range
	{
		float from_value = 0.0f;
		float to_value = 0.0f;
	};

private:

    bool ProjectPointToMeshEdge(const bmgHitRecord*, const gslPoint& approx_pt, gslPoint& exact_pt);

    void GetTriClassIdsForCollapsedQuads(const ftrPrimaryObject* primary_obj,
        int inst_id, uint node1_id, uint node2_id,
        const cowListInt& quad_elems_to_collapse,
        cowListInt& tri_class_ids,
        cowListInt& host_face_ids);

    void BuildElementRewiringMap(const cowListInt& elems_created,
        const cowListInt& elems_deleted,
        uint orig_num_elems,
        cowListInt& element_map);

    void RewireIdOfElementsCreated(cowListInt& elems_created,
        uint orig_num_elems);

    void GetTypesAroundMeshEdge(const bmgHitRecord* hit,
        bool& all_tris, bool& all_quads,
        bool& tri_n_quad_only,
        bool& incompatible_edge);

    //void DeleteElementsInternal(const ftrPrimaryObject* primary_obj,
    //    gmeMesh* mesh, gdyCompositeHit* sel,
    //    bool del_nodes,
    //    bool update_disc_ents = false);
    void DeleteNodesWithElementsInternal(const ftrPrimaryObject* primary_obj, 
        gmeMesh* mesh, gdyCompositeHit* sel,
        bool del_nodes,
        bool update_disc_ents = false);

    int SplitSimilarQuads(ftrPrimaryObject* po, uint instId,
        gmeMesh* mesh,
        const cowListInt& quadElems,
        cowListInt& elemMap,
        omiBlkBitVect& firstDiagQuads);

    void BuildRewireMap(const cowListInt& ents_to_delete, cowListInt& ent_map, int orig_num_ents);



    ftrFeatureList* _feature_list;
    gdyCompositeHitSet _selection_list;


};

#endif