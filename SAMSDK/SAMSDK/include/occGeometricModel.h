/* -*- mode: c++ -*- */
#ifndef occGeometricModel_h
#define occGeometricModel_h

//
// Includes
//

// Begin local includes
#include <omuVarrayInt.h>
#include <caxConstants.h>
#include <caxEnum.h>
#include <caxStruct.h>
#include <gmlEntityArray.h>

// OpenCascade includes
#include <TopoDS_Shape.hxx>
#include <TopoDS_Solid.hxx>
#include <TopoDS_Face.hxx>
/**
 * This is the aci_GeometricModel class
 * It functions as an wrapper for geometricModel related functions
 */

class occGeometricModel
{
public:

	static void DiscretizeEdges(
		TopoDS_Shape body,           ///< OpenCascade body
		int& numEdges,          ///< returned # of edges
		int& numPoints,         ///< returned # of points
		TopoDS_Shape*& coedgeArray,         ///< returned array of coedge
		int*& numPointsInEachEdge,         ///< returned # of points in ea edge
		double*& pointCoords     ///< returned point coordinates
	);

	/*
	static void GetOCCTransform(
			const caxTransform* rigidTransf,///<  Rigid Transform
			SPAtransf& acisTransf   ///< Corresponding OpenCascade transform
		);
	*/

	/**
	 *Returns an ACIS body copied from the input and cleaned
	 * of Back Pointer Attributes and cells as requested
	 */

	/*
	static BODY* CopyBodyAndClean(void* bp,              ///< ACIS Body
		bool make_copy,	          ///< make copy
		bool remove_cells,          ///< remove cells
		bool remove_bpas,           ///< remove BackPointer Attributes
		bool remove_mesh_att = false  ///< remove mesh attributes
	);

	static outcome Transform(BODY* bp,   ///< ACIS Body
		const cax_Transform* mat ///< HKS matrix
	);

	/// Sweeps a given Body along a wire 
	static bool SweepModel(
		COEDGE* startCoedge,              ///< coedge at start of SweepPath
		const cax_Point* handle,     ///< handle of body to sweep
		cax_Vector* localX,          ///< local X axis used to position body
		cax_Transform* bodyTransform,          ///< transform to apply to body
		cax_Transform* pathTransform,          ///< transform to apply to SweepPath
		BODY*& bp,               ///< body to sweep
		const cax_SweepOptions& opt///< misc sweep options
	);

	/// Set which acis version loft command to use
	static void SetLoftApiVersion(int majorVersion, int minorVersion);

	/// Which version of acis loft command will be used

	static void GetLoftApiVersion(int& majorVersion,
		int& minorVersion
	);

	/// Lofts sections to create a body
	static bool Loft(BODY** sections, ///< Sections in space
		int numSections, ///< Number of sections to be lofted
		const cax_Vector* tangents, ///< Tangents at section
		const double* tanfactors,   ///<Tangent Take off Factors
		cax_Point** mapCurves, ///<points defining mapping curves
		int numMaps,     ///< Number of mapping curves
		BODY*& result_body,           ///<Lofted body
		bool is_solid = true
	);

	///  New loft algorithm
	static bool NewLoft(
		int numSections,
		ENTITY_LIST*& sections,
		BODY*& result_body,
		bool is_solid,
		cax_TangentCondition startcon,
		double start_angle,
		double start_mag,
		cax_TangentCondition endcon,
		double end_angle,
		double end_mag,
		bool preview = false
	);
	static bool NewLoft(
		int numSections,
		ENTITY_LIST*& sections,
		BODY*& result_body,
		bool is_solid,
		int num_paths,
		ENTITY_LIST*& paths,
		bool virtual_guides = false,
		bool preview = false);



	static bool ComputeLoftDefaultTangent(ENTITY_LIST& start_sec,
		ENTITY_LIST& end_sec,
		cax_TangentCondition startcon,
		double& start_angle,
		double& start_mag,
		cax_TangentCondition endcon,
		double& end_angle,
		double& end_mag);

	static bool CheckValidLoftPath(int numSections,
		ENTITY_LIST*& sections,
		ENTITY_LIST& path);

	/// Sweeps a given Body along a wire 
	static bool SweepModel1(
		COEDGE* startCoedge,              ///< coedge at start of SweepPath
		BODY*& bp,               ///< body to sweep
		const cax_SweepOptions& opt///< misc sweep options
	);

	static bool GetTolerantToValueEntityList(BODY*,
		double minValue,
		ENTITY_LIST& show_entities,
		bool gm_is_virtual_model);

	static bool GetFreeEdgeList(BODY*,
		ENTITY_LIST& problem_entities);

	static bool GetShortEdgeList(BODY*,
		double showLengthLess,
		ENTITY_LIST& short_entities);

	static bool GetMinimumAreaFaceList(BODY*,
		double minValue,
		ENTITY_LIST& show_entities);

	///  sanity check on entity 
		/// return true if good body                                  
	static bool CheckBody(void* ent,                 ///< any entity whose owner is to be checked
		bool abort_if_problem = false, ///< Abort Criterion (true)returns immediately after finding first problem
		int check_level = 0      ///< (fast,..,slow) with (10,20,30,40,50)
	);

	/// sanity check on entity     
	static bool CheckBodyGetList(
		void* ent,        ///< entity whose owner is to be checked
		ENTITY_LIST* problem_entities,///< Problem Entities
		bool abort_if_problem = false,///< Abort Criterion (true)returns immediately after finding first problem 
		int check_level = 0, ///< (fast,..,slow) with (10,20,30,40,50), 0 is CAE custom level
		bool gm_is_virtual_model = false);

	/// Get a clear understanding of the valid cells
	static bool GetInvalidCellFaces(const BODY* bp,          ///< ACIS Body
		ENTITY_LIST& invalidFaceList
	);

	static bool HasOverlappingVertices(const BODY* bp);

	static bool AreCellsValid(void* bodyEntity);             ///< ACIS Body

	static bool AttachCells(BODY* bp        ///< ACIS Body
	);

	/// remove the scale associated with the body transform
	static bool RemoveBodyScaling(ENTITY_LIST& eList);

	static bool MergeCellsToBody(ENTITY_LIST& entList,
		BODY*& body);
	*/

	/**Check if the faces in the body intersect each other or self-intersect,
	 * returns true if intersections are found
	 */
	
	static bool CheckFaceFaceIntersections(const TopoDS_Shape& bp); ///< Body to be checked

	/// Check if the face self-intersects

	static bool CheckFaceSelfIntersections(const TopoDS_Face& face);


	/// Returns true if BODY has only shell faces
	static bool IsShell(const TopoDS_Shape& bp);

	/// Returns true if BODY has pure wires
	static bool IsWire(const TopoDS_Shape& bp);

	/// Returns true if BODY consists of a single Vertex
	static bool IsVertex(const TopoDS_Shape& bp);

	static bool IsSolid(const TopoDS_Shape& bp);

	///?? can't handle those for now
	static bool IsMixedDimension(const TopoDS_Shape& bp);

	static bool IsPlanar(void* vbody, double tol);

	static bool IsPlanar(void* vbody, double tol, bool force_to_xy); // This is non-const!!

	static bool IsPlanar(void* bp, ///< ACIS Body
		double tol,///< Tolerance
		bool* axis_sym,///<Axi_symmetric Flag
		caxTransform& to_planar, ///< Transfromation Matrix applied
		caxTransform& to_axisymm ///<Transfromation Matrix applied
	);

	static bool IsPureSolid(const TopoDS_Shape& bp);

	static bool IsPureShell(const TopoDS_Shape& bp);

	static bool IsPureWire(const TopoDS_Shape& bp);

	static bool IsPureVertex(const TopoDS_Shape& bp);

	static int GetDimensionType(const TopoDS_Shape& bp);

	///Returns the type of the body referred to by the input identifier
	static caxGMType ValidateType(int id);

	static bool AttachCells(const TopoDS_Shape& bp);

	/*
	static outcome MarkSeams(BODY* swept_body_bp,///< ACIS Body
		uint feat_id    ///< Feature Id
	);

	static outcome DeleteEmptyBodyCells(BODY* body ///< ACIS Body
	);

	static outcome DeleteEmptyLumpCells(LUMP* lump///< ACIS Lump
	);


	static void GetEdgeList(const BODY* bp,///< ACIS Body
		ENTITY_LIST& edgeList   ///< edges (NOT coedges)
	);

	static void GetCellList(const BODY* bp,///< ACIS Body
		ENTITY_LIST& cellList,   ///< cells
		bool use_traversal_cache = true
	);

	/// Gets all imprecise entities in a given body 
	static void GetImpreciseEntityList(BODY* bp,///< ACIS Body
		ENTITY_LIST& impList///< Imprecise Entity List
	);

	/// Gets all tolerant entities in a given body 
	static void GetTolerantEntityList(BODY* bp,          ///< ACIS Body
		ENTITY_LIST& tolList ///< Tolerant Entity List
	);
	/// Get max value of tolerant for all Tedges and Tvertices
	static double GetMaxGapValue(BODY*);

	static void GetShellList(const BODY* bp,        ///< ACIS Body 
		ENTITY_LIST& shellList   ///< shells
	);

	/// Get Edges on Shell faces
	static void GetEdgesOnShells(const BODY* bp,  ///< ACIS Body 
		ENTITY_LIST& shell_edge_list  ///<Shell edge List
	);

	///Get Coedges on solid faces
	static void GetCoedgesOnSolids(const BODY* bp,///< ACIS Body
		ENTITY_LIST& solid_coedge_list ///< Coedges List
	);

	static void GetSolidFaces(const BODY* bp, ///< ACIS Body
		ENTITY_LIST& solid_face_list ///< Face List
	);


	static void GetShellFaces(const BODY* bp, ///< ACIS Body
		ENTITY_LIST& shell_face_list ///< Face List
	);

	static void GetShellVertices(const BODY* bp, ///< ACIS Body
		ENTITY_LIST& shell_vert_list  ///< Shell Vertices List
	);

	static void GetWireCoedges(const BODY* bp, ///< ACIS Body
		ENTITY_LIST& wire_coedges_list  ///< Wire Coedges List
	);

	static void GetConnectedWireCoedgesFromEndPt(ENTITY_LIST& iGivenWireCoedges,
		const cax_Point* ipGivenPt,
		ENTITY_LIST& oConnWireCoedges);

	static void SetContainment(BODY* body);     ///< ACIS Body

	/// wrapper for api_delete_face
	static outcome DeleteFace(FACE* fc,///< ACIS Face
		bool delete_cells = false);

	///Fills given List with corresponding topological entities in body.
	static void Traverse(const BODY* bp,///< ACIS Body
		ENTITY_LIST& faceList,   ///< faces
		ENTITY_LIST& coedgeList,   ///< coedges
		ENTITY_LIST& vertexList,///< vertices
		bool use_traversal_cache = true
	);

	static bool Delete(void* body_vp  ///< Body to be deleted
	);
	/// Call 
	static void AlignVertices(BODY* body);

	static outcome RemoveSeams(BODY* body,///
		uint feat_id,
		bool delete_marks = true
	);

	static bool DeleteEdges(ENTITY_LIST& coedges,
		bool addVertices = false
	);

	static bool DeleteVertices(ENTITY_LIST& coedges
	);

	static bool DeleteCells(ENTITY_LIST&
		cells
	);

	static bool DeleteAllCells(BODY*);

	static bool AddCells(ENTITY_LIST& faces,
		const aci_VarrayInt& default_sides
	); // from aci_cell.h
	static bool IsBodyDelete();
	static void CountEntities(void* body_vp,
		int& vtx_cnt,
		int& coedge_cnt,
		int& face_cnt,
		int& cell_cnt
	);

	//From aci_solid.h
	static bool SplitCells(const FACE* splittingFace,    ///< face of shell used to split cell
		ENTITY_LIST& cells,    ///< cells on solid to be split
		cax_Transform* t1,    ///< SG transform
		cax_Transform* t2, ///< SLD Transform
		bool locate_trimming_cells = true
	);

	static outcome SaveCellAttrsOnBody(CELL3D* cell, ///< cell
		BODY* body    ///< Body
	);

	static  bool DeleteFaces(ENTITY_LIST& faces, ///< Face List to be deleted
		bool delete_cells = false);

	static FACE* GetMarkedFace(BODY* body  ///< ACIS Body
	);

	static void GetMarkedFaces(void* body_vp, ///< ACIS Body
		ENTITY_LIST& marked_faces /// List of Marked Faces
	);
	static void CollectWireCoedges(const BODY* body, ENTITY_LIST& wires);
	static bool FindValidLoop(ENTITY_LIST& input_edges,
		ENTITY_LIST& loop_edges,
		ENTITY_LIST& faces, //Use empty list for add faces
		bool& tedges);
	static void ValidateVertices(ENTITY_LIST& input_verts);
	static void CleanTraces(BODY* body);
	static void DeleteEmptyShells(BODY* body);
	static void DeleteEmptyLumps(BODY* body);
	static void RemoveFromWireList(BODY* body, ENTITY_LIST& all_wires);
	static void DeleteMeshAttr(BODY* body, bool deleteFacePtAttr);
	static int GetFace3DCells(const FACE* given_face, CELL3D* cells[2]);
	static void CheckEntity(ENTITY* e, ENTITY_LIST* problem_list);
	static bool GetRelatedFaces(ENTITY* ent, ENTITY_LIST& facesToCheck);
	static bool GetRelatedEntities(ENTITY_LIST& faces,
		ENTITY_LIST& entities);
	static int CheckFaces(ENTITY_LIST& faces, bool msg = false);
	static bool DoesToleranceExceed(ENTITY_LIST& faces,
		double value,
		double& maxTol, bool msg = false);
	static bool HasInternalDoubleSidedFaces(BODY* bp);
	static bool EntityListLookup(ENTITY_LIST& list, ENTITY* ent);
	static bool CoplanarWires(void* bp, double tol, cax_Point& root,
		cax_Vector& normal, bool only_wires,
		aci_VarrayPtr& pnts);

	// Delete imported attribs, not native to ACIS includes. HKS,GSSL and others
	static void DeleteImportedAttribs(ENTITY_LIST& elist);


	static bool HasMark(const ENTITY* ent, int type);
	static aci_BoolMark* Mark(ENTITY* ent, int type);
	static void MarkFaceCoedges(FACE* face);


	static bool RemoveWires(BODY* body);

private:
	static outcome AlignWithEdge(
		cax_Transform*,       // transform to apply to aligned body
		const cax_Point*,        // handle of aligned body
		BODY*&,        // body to align
		const COEDGE* const, // coedge to align body with
		const cax_Vector&,       // local X axis at start of coedge
		const SPAtransf&);      // transform to apply to coedge

	static bool HasSolidPart(BODY* bp);
	static bool HasSolidPart(LUMP* lump);

	static void DeleteBoolMarks(BODY* swept_body_bp);
	static outcome CreateBoolMarks(BODY* solid_body, bool add_up_to_marks);

	static outcome RestoreLumpCells(FACE* given_face);
	static outcome DeleteSpurs(BODY* swept_body_bp);
	static bool OnlyCoplanarFaces(void* bp,
		cax_Point& root, cax_Vector& nrm,
		bool& only_wires);

	static BODY* CreateLimitingBody(FACE* face, bool remove_internal_loops);
	static bool IsNeutralFace(FACE* face);
	static bool ProcessLumpBottomFace(LUMP* lump);
	static bool ProcessBottomFace(BODY* body);
	static void MarkEdgesToDiscard(BODY* body);
	static bool IsBadFace(FACE* face, bool& limiting_face);
	static bool DeleteExtraFaces(BODY* body, bool is_wire);
	static bool IsEmptyEdge(COEDGE* coedge);
	static LUMP* GetFaceLump(FACE* given_face);
	static void DeleteTempMarks(ENTITY* ent);
	static bool EdgeIsClear(EDGE* edge);
	static CELL3D* GetCleanCell(ATTRIB_CELL* cell_attrib);
	static outcome DeleteEmptyCShells(CELL3D* cell);
	static outcome DeleteEmptyCells(ATTRIB_CELL* cell_attrib);
	static void GetGslTransform(const SPAtransf& acis_transform,
		cax_Transform& rigid_transform);
	static bool KeepDiscardFace(FACE* face, int action);
	static uint CountPersAttrib(ENTITY* ep);
	static void AppendToProblemList(ENTITY* ent, ENTITY_LIST* problem_list);
	// Will return true if the passed in vertex is an attachment point/line
	// or if it is in the vicinity of attachment points/lines
	static bool RelatedToAttachmentVerts(ENTITY* vert, double tol = 1e-3);
	static void FindSeams(BODY* body, ENTITY_LIST& seam_list, uint feat_id,
		bool delete_marks);
	static void CleanWireList(ENTITY* list_owner, int& wire_id);
	static bool CleanWire(WIRE* wire, int wire_id);
	static void MoveAttrs(ENTITY* from, ENTITY* to);
	static void MergeAttrs(aci_BoolMark* holders[2]);
	static void MarkCells(LUMP* lump, int index);
	static CELL3D* FindUnmarkedCell(LUMP* lump);
	static void MergeOneWay(ENTITY* owner1, ENTITY* owner2, bool delete_owner1);
	static void CollapseDuplicateVertices(ENTITY_LIST& list);
	//from aci_solid.h

	static outcome TrimToCells(BODY*&,        // body to be trimmed
		ENTITY_LIST&,
		bool locate_trimming_cells);

	static int GetCellIndex(CELL3D* cell, bool remove);

	// for loft
	static bool BuildLoftSections(
		int numSections,
		ENTITY_LIST*& sections,
		ENTITY_LIST& wires
	);
	*/

public:
	/* todo
	static aci_BoolMark* SaveCellAttrsOnHolder(CELL3D* cell, int cell_ind);

	static void DistributeCellIndex(CELL3D* cell, int cell_ind);
	static bool RestoreCellAttrs(BODY* body, ENTITY_LIST& holders);
	static void DeleteFaceFacetAttr(BODY* body);
	static outcome CopyCell(CELL3D* cell,
		BODY*& cell_b0dy);


	static void OverwriteModOpIds(void* vbody,
		uint operation);


	static void AddPersIds(void* vbody,
		uint operation = 0, ///< default is 0, Boolean
		bool loseSketchEntIdAttr = false);

	static void RemoveCells(void* vbody);

	static int GetVertices(void* vbody, ENTITY_LIST& vertices);
	static int GetNumberOfCells(void* vbody);
	static int GetNumberOfVertices(void* vbody);

	static bool AttachCellsByFaces(void* vbody);

	static bool HasFreeEdges(void* vbody);

	static void PositionBody(void* vbody,
		const cax_Transform& m1,
		const cax_Transform& m2);

	/// from entire BODY, with API_BEGIN
	static bool DeleteHKSAttrs(void* body,
		int aType,///< -1 means all HKS attribs
		bool complete_to_descendents);
	static  bool DeleteHKSAttrs(ENTITY_LIST& entities,
		int aType, ////< -1 means all HKS attribs
		bool complete_to_descendents);

	/// from entire BODY, with API_BEGIN
	static bool DeleteGSSLAttrs(void* body);

	/// from entire BODY, with API_BEGIN
	static bool DeleteAttrs(void* body,
		int mType,
		int aType,/// -1 means all attribs of type mType
		bool complete_to_descendents);

	/// one entity only, no API_BEGIN
	static void DeleteEntityAttrs(ENTITY* vbody,
		int mType,
		int aType = -1); /// -1 means all attribs of type mType


	static bool Integrity(void* vbody,
		bool full);

	/// returns volume
	static double MassProps(void* vbody,
		cax_Point& cofg,
		cax_Transform& inertia,
		double accuracy);

	static void Scale(void* vbody,
		double scale);

	static void Mirror(void* vbody, cax_Point pnt, cax_Vector vec);

	static void SetBodyAsShell(void* vbody);

	static cax_BBox GetBodyBox(void* vbody,
		bool originally_good_body,
		cax_BodyPrecision tolerant);

	static void Traverse(void* vbody,
		ENTITY_LIST& cell_list,
		ENTITY_LIST& face_list,
		ENTITY_LIST& coedgelist,
		ENTITY_LIST& vertex_list,
		bool use_traversal_cache = true);

	*/
	static void FillOCCPointers(
		const TopoDS_Shape& vbody,
		int& cell_cnt, 
		int& face_cnt,
		int& coedge_cnt, 
		int& vert_cnt,
		TopoDS_Shape*& cell_vpp, 
		TopoDS_Shape*& face_vpp,
		TopoDS_Shape*& coedge_vpp, 
		TopoDS_Shape*& vert_vpp
	);
	/*
	static void PushFeatureIds(void* vbody, uint id);

	static bool IsOpenWire(void* vbody);

	static COEDGE* AnyCoedge(void* vbody);

	static FACE* AnyFace(void* vbody);

	static const COEDGE* CommonCoedge(const VERTEX* from,
		const VERTEX* to);

	/// combine the list of bodies into a single body
	static bool MergeBodies(BODY*& body,
		BODY** bodies,
		const aci_VarrayPtr& xforms,
		bool regular,
		aci_VarrayInt& nonMergedBodyIds);

	static bool SubtractBodies(BODY*& resultBody,
		BODY* baseBody,
		const cax_Transform& baseXform,
		BODY** bodiesToSubtract,
		const aci_VarrayPtr& xforms,
		aci_VarrayInt& nonSubtractedBodies,
		bool keep_intersections);

	static void DeleteEdgeSeeds(ENTITY_LIST&);

	static bool DeleteIsolatedVerticesFromBody(BODY* iBody);
	*/
};

#endif  // #ifdef occGeometricModel_h