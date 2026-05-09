/* -*- mode: c++ -*- */
#ifndef SAMAdvanceMeshEditWork_h
#define SAMAdvanceMeshEditWork_h
// Begin Local Includes
//
#include <SAMReMesh.h>
#include <rgnFUtils.h>
#include <gmeMeshModifier.h>
#include <gmeSymConst.h>
#include <gmeTypes.h>
/* todo
#include <brpNodeGcRelation.h>
*/
#include <gdyCompositeHitSet.h>
//#include <cowList.T>
#include <cowListInt.h>
#include <cowListUint.h>
#include <gslPoint.h>

#include <SAMMeshEditTypes.h>

#include <shpTypes.h>
#include <BasicConstants.h>
#include <SAMMeshEditEnum.h>

#include <basNewModel.h>
#include <ptoKPart.h>
#include <kseCSection.h>
#include <kbpCBeamProfileContainer.h>
//
// SECTION: Forward Declarations
//
class ftrFeatureList;
class dtuDatumCsys;
class ftrPrimaryObject;
class bmeNodeData;
class bmeElementData;
class bmgHitRecord;
class bmeMesh;
class utiCoordCont3D;
class kbpCBeamProfile;

//
// Class definitions
//

struct BeamIDAndCoordinates
{
	
	int elemId;
	cowList<str_NODE> Nodes;
	BeamIDAndCoordinates()
	{
		elemId = -1;
		Nodes.Clear();
	}

};

class SAMAdvanceMeshEditWork : public SAMReMesh
{
public:

    // Constructors, Destructor
    SAMAdvanceMeshEditWork(ftrFeatureList* flist);
    ~SAMAdvanceMeshEditWork();

	enum meshErrorEnm
	{
		CALCULATION_SUCCESS =0,
		CALCULATION_FAILED,
		NODE_NOT_FOUND,   
		ELEMENT_NOT_FOUND,
		NO_MESH,
		NO_NODE,
		NO_ELEMENT,
		NO_BEAM,
		NODE_DUPLICATION,
		ELEMENT_DUPLICATION,
		INVALID_PARAM,
		INVALID_SELECTION
	};
    // Member functions
	// builds up the _selection_list member of the class from
	// the HitRecords stored in selection. The hits are sorted out
	// according to their type and inst_id.
	bool BuildScopedSelections(const gdyCompositeHitSet* selection, rgnCSetType entity_type);

	bool threeNodesRounding(GEOPoint P1,
		GEOPoint P2,
		GEOPoint P3,
		int nodesNum,
		cowList<str_NODE>& Point,
		int& nodeStartIndex);

	bool generateArcNodesIn2D(GEOPoint point1,
		GEOPoint centerNode,
		int segment,
		double angle,
		cowList<str_NODE>& arcNodes);

	bool generateArcNodes2DTo3D(RE_COORDSYS localCoord,
		GEOPoint point1,
		GEOPoint centerNode,
		int segment,
		double angle,
		cowList<str_NODE>& arcNodes,
		int& nodeStartIndex);

	bool filterPointsOnSegment(const cowList<str_NODE>& manyNodes,
		const str_EDGE& segment,
		cowList<str_NODE>& lineNodes,
		double epsilon = 1e-6);

	void sortPointsByDistance(const cowList<str_NODE>& points, 
		const str_NODE& pointA, 
		cowList<str_NODE>& newNodesList,
		cowListInt& newIDsList
		);
	/**
	 * @brief Mesh operation error information handler
	 *
	 * This function processes mesh error enumeration types, generates corresponding error messages,
	 * and returns standardized error codes. It provides a unified way to handle various mesh operation
	 * errors with user-friendly messages.
	 *
	 * @param[in] enm  Mesh error enumeration type identifying the specific error
	 * @param[in] name 
	 * @return int Error code corresponding to the error type (negative values indicate errors)
	 *
	 * @details Supported error types and their handling:
	 * - NO_MESH: No mesh in current part, returns -444
	 * - NO_NODE: Missing nodes required for computation, returns -445
	 * - NO_ELEMENT: Missing elements required for computation, returns -446
	 * - NO_BEAM: Missing beam elements required for computation, returns -447
	 * - NODE_DUPLICATION: Duplicate nodes selected, returns -448
	 * - ELEMENT_DUPLICATION: Duplicate elements selected, returns -449
	 * - INVALID_PARAM: Invalid parameter, returns -450
	 *
	 * @note Important considerations:
	 * - All error codes are negative values for easy distinction from normal return values
	 * - Error codes range from -444 to -450, with reserved space for future expansion
	 * - Uses QT_TR_NOOP_UTF8 macro for multilingual internationalization support
	 * - Displays error messages through cmdCWIP::Instance().Warning()
	 *
	 * @see meshErrorEnm Error enumeration type definition
	 * @see cmdCWIP Command warning interface class
	 */
	int displayMessage(meshErrorEnm enm, QString name = "");

	void UpdateMeshInformation(gmeMesh* mesh, cowListInt elemIDs);

	 /**
	  * @brief Creates a polyline from a sequence of nodes
	  *
	  * This function creates a series of linear elements (LINE2) connecting nodes in sequence to form a polyline.
	  *
	  * @param[in] primary_obj Primary object pointer for element association
	  * @param[in] nodeIds Ordered list of node IDs defining the polyline path
	  * @param[in] inst_id Instance ID (typically bdoDefaultInstId)
	  * @param[in] insertNodes Flag indicating whether to insert intermediate nodes
	  * @return int Operation status:
	  *             - 0: Success
	  *             - -1: Creation failed
	  *             - Other negative values: Refer to displayMessage function
	  *
	  * @note Important considerations:
	  * - Nodes must be provided in sequential order
	  * - Consecutive nodes must have distinct IDs
	  * - The function creates LINE2 elements between consecutive nodes
	  * - When insertNodes is true, additional nodes may be created along the path
	  */
	int createPolyline(const ftrPrimaryObject* primary_obj,
		const cowListInt nodes,
		const int inst_id,
		bool insertNodes);

	 /**
	  * @brief Creates an arc from three points
	  *
	  * This function generates a circular arc defined by three nodes and creates linear segments along the arc.
	  *
	  * @param[in] primary_obj Primary object pointer for element association
	  * @param[in] nodeIds List of exactly three node IDs defining the arc
	  * @param[in] segments Number of segments to divide the arc into
	  * @return int Operation status:
	  *             - 0: Success
	  *             - -1: Creation failed
	  *             - Other negative values: Refer to displayMessage function
	  *
	  * @note Important considerations:
	  * - Requires exactly three distinct nodes
	  * - Nodes must not be collinear
	  * - Arc segments must be ≥ 2 for proper curve representation
	  * - Creates LINE2 elements between calculated points
	  */
	int createArc(const ftrPrimaryObject* primary_obj, cowListInt nodeIds, int segments);

	void newEqualNodesData(int& NodeStartIndex, str_NODE NodesData,
		g3dVector Distance, cowListFloat& coords, int nodesNum, cowListInt& nodesArray);

	void EqualNodesData(int NodeStartIndex, g3dVector DistanceList, vector<str_NODE> selNodesData,
		cowListFloat& coords, int nodesNum, vector<cowListInt>& nodeArray);

	/**
	 * @brief Generates multiple nodes along a specified direction for each input node
	 *
	 * This function creates a linear sequence of nodes for each input node by copying
	 * it along a given direction vector at equal intervals. The original node is included
	 * as the first point in each sequence.
	 *
	 * @param[in,out] NodeStartIndex Starting node index (updated to next available index)
	 * @param[in] DistanceList Direction vector for node offset
	 * @param[in] originalNode List of original nodes
	 * @param[in] nodesNum Number of new nodes to generate per original node
	 * @param[out] lineNodeId Output: Node ID sequences (each sequence includes original + new nodes)
	 * @param[out] newNodes Output: Newly created node data
	 *
	 * @note Each output sequence contains (nodesNum + 1) nodes:
	 *       - Position 0: Original node
	 *       - Positions 1-nodesNum: Newly generated nodes
	 */
	void CreateNodesFromMultiplePointsAlongVector(int& NodeStartIndex,
		const g3dVector& DistanceList,
		const cowList<str_NODE>& originalNode,
		int nodesNum,
		cowList<cowListInt>& lineNodeId,
		cowList<str_NODE>& newNodes);

	/**
	 * @brief Create multiple nodes along a specified direction from a single source node
	 *
	 * This function generates a sequence of nodes by copying a source node along a given direction vector at equal intervals.
	 * The original node is included as the first point in the sequence.
	 *
	 * @param[in,out] startNodeIndex Starting node index (updated to next available index)
	 * @param[in] direction Direction vector for node offset
	 * @param[in] sourceNode Original node data
	 * @param[in] numberOfCopies Number of new nodes to generate
	 * @param[out] nodeSequence Output: Node ID sequence (includes original + new nodes)
	 * @param[out] newNodes Output: Newly created node data (excluding original node)
	 */
	void CreateNodesFromSinglePointAlongVector(
		int& startNodeIndex,
		const g3dVector& direction,
		const str_NODE& sourceNode,
		int numberOfCopies,
		cowListInt& nodeSequence,
		cowList<str_NODE>& newNodes);

	/**
	 * @brief Create quadrilateral elements from two node sequences
	 *
	 * This function generates quadrilateral elements by connecting two parallel node sequences.
	 * Ensures proper node connection order for valid element creation.
	 *
	 * @param[in] copyTimes Number of elements to create (determined by sequence length)
	 * @param[in] nodeArray1 First node ID sequence
	 * @param[in] nodeArray2 Second node ID sequence
	 * @param[out] elemNodes Output: Element connectivity list
	 * @param[out] elemLabels Output: Element label list
	 * @param[in,out] elemNextLabel Next available element label (updated during creation)
	 */
	void addNewQuadElementsOptimized(int copyTimes,
		const cowListInt& nodeArray1,
		const cowListInt& nodeArray2,
		cowListInt& elemNodes,
		cowListInt& elemLabels,
		int& elemNextLabel);

	/**
	 * @brief Generate equal nodes along a vector from a single point
	 *
	 * Creates multiple nodes at equal intervals along a specified direction vector from a source node.
	 *
	 * @param[in,out] NodeStartIndex Starting node index (updated during creation)
	 * @param[in] DistanceList Direction vector for node offset
	 * @param[in] selNodesData Source node data
	 * @param[in] nodesNum Number of new nodes to create
	 * @param[out] nodeIds Output: New node IDs
	 * @param[out] newNodes Output: New node data
	 */
	void EqualNodesData(int& NodeStartIndex,
		g3dVector DistanceList,
		str_NODE selNodesData,
		int nodesNum,
		cowListInt &nodeIds,
		cowList<str_NODE>& newNodes);

	/**
	 * @brief Update element sets during mesh editing operations
	 *
	 * Handles set updates when replacing original elements with new elements during mesh editing.
	 *
	 * @param[in] primary_obj Primary object pointer
	 * @param[in] originalElemIDs Original element IDs to replace
	 * @param[in] newElemLabel New element labels
	 * @param[out] originalNodeID Output: Original node IDs
	 * @param[out] newNodeID Output: New node IDs
	 * @return bool True if update successful, false otherwise
	 */
	bool SAMAdvanceMeshEditWork::updateSetInMeshEditWork(const ftrPrimaryObject* primary_obj,
		const cowListInt& originalElemIDs,
		const cowListInt& newElemLabel,
		cowListInt& originalNodeID,
		cowListInt& newNodeID);
		
	/**
	 * @brief Create linear elements by copying nodes along a direction vector
	 *
	 * Generates linear elements (LINE2) by copying selected nodes along a specified direction vector.
	 * Supports mesh backup and undo functionality.
	 *
	 * @param[in] primary_obj Primary object pointer for element association
	 * @param[in] nodeIds List of node IDs to copy
	 * @param[in] direction Direction vector for copying
	 * @param[in] copyTimes Number of copies to make
	 * @return int Operation status: 0=success, non-zero=error
	 *
	 * @note Important considerations:
	 * - Input node IDs must exist in current mesh
	 * - Direction vector determines offset direction and distance
	 * - Number of segments created = nodeIds.Length() * copyTimes
	 * - Automatically assigns new node/element labels
	 * - Supports undo/redo through backup mechanism
	 */
    int pointToLine(const ftrPrimaryObject* primary_obj, 
		const cowListInt& nodeIds,
		g3dVector direction,
		int copyTimes);

	/**
	 * @brief Extrude linear elements to create shell elements
	 *
	 * Extrudes beam elements along a specified direction vector to create quadrilateral shell elements.
	 * Optionally deletes original beam elements and handles node mapping automatically.
	 *
	 * @param[in] primary_obj Primary object pointer for element association
	 * @param[in] elementNodeInfos Selected element information (IDs, endpoints, element type)
	 * @param[in] direction Extrusion direction vector
	 * @param[in] copyTimes Number of extrusion layers
	 * @param[in] deleteBeam Flag to delete original beam elements
	 * @return int Operation status: 0=success, non-zero=error
	 *
	 * @note Important considerations:
	 * - Beam elements must have exactly 2 nodes
	 * - Elements parallel to extrusion direction are skipped
	 * - Node mapping optimizes duplicate calculations
	 * - Supports undo/redo functionality
	 * - Automatic node/element ID assignment
	 */
	int lineToShell(const ftrPrimaryObject* primary_obj, 
		const cowList<SelectedBeamElement>& elementNodeInfos,
		g3dVector direction,
		int copyTimes, 
		bool deleteBeam);

	
	/**
	 * @brief Extrude shell elements to create solid elements
	 *
	 * Extrudes shell elements (quads/tris) along a direction vector to create solid elements (hexahedrons/wedges).
	 * Supports quadrilateral→HEX8 and triangular→WEDGE6 conversion with optional deletion of original shells.
	 *
	 * @param[in] primary_obj Primary object pointer for element association
	 * @param[in] elementIds Original shell element IDs
	 * @param[in] eachElementNodeIDs Node IDs for each shell element
	 * @param[in] direction Extrusion direction vector
	 * @param[in] copyTimes Number of extrusion layers
	 * @param[in] deleteElement Flag to delete original shell elements
	 * @return int Operation status: 0=success, non-zero=error
	 *
	 * @note Important considerations:
	 * - Supports quadrilateral (4-node) and triangular (3-node) shells
	 * - Quad→HEX8, Triangle→WEDGE6 conversion
	 * - Skips elements parallel to extrusion direction
	 * - Node mapping optimizes duplicate calculations
	 * - Supports undo/redo functionality
	 */
	int shellToSolid(const ftrPrimaryObject* primary_obj,
		const cowListInt& elementIds,
		const cowList<cowListInt>& eachElementNodeIDs,
		g3dVector direction,
		int copyTimes,
		bool deleteElement);

	
	/**
	 * @brief Create revolved mesh from edges/beams
	 *
	 * Generates a solid of revolution by rotating selected edges/beams around a specified axis.
	 * Supports conical and cylindrical surfaces with optional node merging.
	 *
	 * @param[in] primary_obj Primary object pointer for element association
	 * @param[in] nodeIds Rotation axis node IDs (2 nodes)
	 * @param[in] beamIds Beam element IDs to revolve
	 * @param[in] eachElementNodeIDs Node IDs for each beam element
	 * @param[in] angle Rotation angle (degrees)
	 * @param[in] arcCount Number of rotation segments
	 * @param[in] merge Flag to merge coincident nodes
	 * @param[in] tolerance Node merging tolerance
	 * @return int Operation status: 0=success, non-zero=error
	 *
	 * @note Special case handling:
	 * - Warns and aborts if rotation axis is too short
	 * - Warns and skips edges collinear with axis
	 * - Skips invalid beam elements (≠2 nodes)
	 */
	int revolution(const ftrPrimaryObject* primary_obj,
		cowListInt nodeIds,
		cowListInt beamIds,
		cowList<cowListInt> eachElementNodeIDs,
		double angle,
		int arcCount,
		bool merge,
		double tolerance);

	//todo
	bool rebuildBeam(const ftrPrimaryObject* primary_obj,
		int ByNumOfDivisionState,
		int NumOfDivision,
		double SplitLength,
		cowList<cowListInt>& selectedElemToNodeIDs,
		cowList<EdgeWithCoordinates>& selectedElemNodesPos,
		cowListInt selectedElemLabel,
		cowListInt selectedElemID,
		cowListInt deleteElemID,
		cowListInt& newElemLabel);


	/**
	 * @brief Insert nodes on edges at specified length intervals
	 *
	 * Splits edges into shorter segments by inserting nodes at regular length intervals.
	 *
	 * @param[in,out] nodeNextID Next available node ID (updated during operation)
	 * @param[in] length Target segment length
	 * @param[in] elementIds Element IDs to process
	 * @param[in] continuousLine Edge data with coordinates
	 * @param[out] newNodesData Output: New node data
	 * @param[out] newEdgeVector Output: New edge data
	 * @param[out] deleteBeamID Output: IDs of elements to delete
	 * @param[in] roundUp Division calculation method (true=ceil, false=round)
	 * @return int Operation status: 0=success, -1=error
	 */
	int insertNodesPerLineByLength(int& nodeNextID,
		double length,
		cowListInt elementIds,
		cowList<str_EDGE> originalBeams,
		cowList<str_EDGE>& newBeams,
		cowList<str_NODE>& newNodesData,
		cowListInt& deleteBeamID,
		bool roundUp = true);

	/**
	 * @brief Insert nodes on edges at specified count
	 *
	 * Splits edges into equal segments by inserting a specified number of nodes.
	 *
	 * @param[in,out] nodeNextID Next available node ID (updated during operation)
	 * @param[in] numDivisions Number of segments to create
	 * @param[in] elementIds Element IDs to process
	 * @param[in] continuousLine Edge data with coordinates
	 * @param[out] newNodesData Output: New node data
	 * @param[out] newEdgeVector Output: New edge data
	 * @param[out] deleteBeamID Output: IDs of elements to delete
	 * @return int Operation status: 0=success, -1=error
	 */
	int insertNodesPerLineByNumber(int& nodeMaxID,
		int numDivisions,
		cowListInt elementIds,
		cowList<str_EDGE> originalBeams,
		cowList<str_EDGE>& newBeams,
		cowList<str_NODE>& newNodesData,
		cowListInt& deleteBeamID);

	/**
	 * @brief Insert nodes on edges at specified ratio
	 *
	 * Inserts a single node on each edge at a specified ratio along its length.
	 *
	 * @param[in,out] nodeNextID Next available node ID (updated during operation)
	 * @param[in] proportion Insertion ratio (0-1)
	 * @param[in] elementIds Element IDs to process
	 * @param[in] continuousLine Edge data with coordinates
	 * @param[out] newNodesData Output: New node data
	 * @param[out] newEdgeVector Output: New edge data
	 * @param[out] deleteBeamID Output: IDs of elements to delete
	 * @param[in] fromStart Insertion direction (true=from start, false=from end)
	 * @return int Operation status: 0=success, -1=error
	 */
	int insertNodesPerLineByRatio(int& nodeNextID,
		double proportion,
		cowListInt elementIds,
		cowList<str_EDGE> originalBeams,
		cowList<str_EDGE>& newBeams,
		cowList<str_NODE>& newNodesData,
		cowListInt& deleteBeamID,
		bool formStart = true);

	/**
	 * @brief Insert nodes on edges at specified distance
	 *
	 * Inserts a single node on each edge at a specified distance from start/end.
	 *
	 * @param[in,out] nodeNextID Next available node ID (updated during operation)
	 * @param[in] distance Insertion distance
	 * @param[in] elementIds Element IDs to process
	 * @param[in] continuousLine Edge data with coordinates
	 * @param[out] newNodesData Output: New node data
	 * @param[out] newEdgeVector Output: New edge data
	 * @param[out] deleteBeamID Output: IDs of elements to delete
	 * @param[in] fromStart Measurement direction (true=from start, false=from end)
	 * @return int Operation status: 0=success, -1=error
	 */
	int insertNodesPerLineByDistance(int& nodeNextID,
		double distance,
		cowListInt elementIds,
		cowList<str_EDGE> originalBeams,
		cowList<str_EDGE>& newBeams,
		cowList<str_NODE>& newNodesData,
		cowListInt& deleteBeamID,
		bool formStart =  true);

	int insertNodesPerLineByNode(str_NODE aNode,
		int elementId,
		cowList<str_EDGE> originalBeams,
		cowList<str_EDGE>& newBeams,
		cowListInt& deleteBeamID);

	int insertNodesPerLineByProjection(int& nodeStartID, 
		str_NODE aNode,
		int elementId,
		cowList<str_EDGE> originalBeams,
		cowList<str_EDGE>& newBeams,
		cowList<str_NODE>& newNodesData,
		cowListInt& deleteBeamID);

	int insertNodesPerLineByLine(int& nodeStartID,
		cowList<str_NODE> twoNodes,
		cowListInt elementIds,
		cowList<str_EDGE> originalBeams,
		cowList<str_EDGE>& newBeams,
		cowList<str_NODE>& newNodesData,
		cowListInt& deleteBeamID);

	int insertNodesPerLineByPlane(int& nodeStartID,
		int planeType,
		double value,
		cowListInt elementIds,
		cowList<str_EDGE> originalBeams,
		cowList<str_EDGE>& newBeams,
		cowList<str_NODE>& newNodesData,
		cowListInt& deleteBeamID);

	int createBeam(int& elemNextLabel, cowList<str_EDGE> Beams, cowListInt& ELEMLabel, cowListInt& ELEMNode);
	int getBeamNodes(cowListInt beamList, cowList<str_EDGE>& BeamNodes);
	/**
	 * @brief Split beam elements using various methods
	 *
	 * Splits beam elements using different segmentation methods (by count, length, ratio, or distance).
	 * Creates new nodes and elements while updating mesh topology.
	 *
	 * @param[in] primary_obj Primary object pointer for element association
	 * @param[in] breakType Splitting method enumeration
	 * @param[in] elementIds Beam element IDs to split
	 * @param[in] num Number of segments (count method)
	 * @param[in] length Segment length (length method)
	 * @param[in] ratio Split ratio (ratio method)
	 * @param[in] distance Split distance (distance method)
	 * @param[out] beamNodeIds Output: New node IDs
	 * @param[in] formStart Operation direction (true=from start)
	 * @return int Operation status: 0=success, non-zero=error
	 */
	int breakBeam(const ftrPrimaryObject* primary_obj,
		BreakBeamTypeEnum breakType,
		cowListInt elementIds,
		int num,
		double length,
		double ratio,
		double distance,
		cowListInt& beamNodeIds,
		cowListInt userNodesLabel,
		bool formStart = true,
		bool userSet = false
		);

	//int breakBeamByProjection(const ftrPrimaryObject* primary_obj,
	//	int type,
	//	cowListInt elementIds,
	//	int projectionNodeID,
	//	cowListInt& beamNodeIds,
	//	cowListInt userNodesLabel,
	//	bool userSet = false
	//);

	int breakBeamByProjection(const ftrPrimaryObject* primary_obj,
		int type,
		cowListInt elementIds,
		int projectionPointLabel,
		cowListInt& beamNodeIds,
		cowListInt userNodesLabel,
		bool userSet = false
	);

	int breakBeamByPoint(const ftrPrimaryObject* primary_obj,
		BreakBeamTypeEnum breakType,
		cowListInt elementIds,
		cowListInt nodeIDs,
		cowListInt& beamNodeIds,
		double tol,
		cowListInt userNodesLabel,
		bool userSet = false
	);

	int breakBeamByPoints(const ftrPrimaryObject* primary_obj,
		cowListInt elementIds,
		cowListInt nodeLabels,
		cowListInt& beamNodeIds,
		double tol,
		cowListInt userNodesLabel,
		bool userSet = false
	);

	int breakBeamByPlane(const ftrPrimaryObject* primary_obj,
		cowListInt elementIds,
		int type,
	    double offset,
		cowListInt& beamNodeIds,
		cowListInt userNodesLabel,
		bool userSet = false
	);


	/**
	 * @brief Create beam elements from edge definitions
	 *
	 * Creates beam elements from a list of edge definitions (node pairs).
	 *
	 * @param[in] primary_obj Primary object pointer for element association
	 * @param[in] edgeNodes List of edge definitions (each sublist contains two node IDs)
	 * @return int Operation status: 0=success, non-zero=error
	 */
	int createBeamByEdge(const ftrPrimaryObject* primary_obj,
		cowList<cowListInt> edgeNodes);

	
	/**
	 * @brief Find common elements between two lists
	 *
	 * Returns the intersection of two integer lists.
	 *
	 * @details Execution process:
	 * 1. Initialize empty result list
	 * 2. Iterate through first list
	 * 3. Check if element exists in second list
	 * 4. Add to result list if found
	 *
	 * @param[in] list1 First integer list
	 * @param[in] list2 Second integer list
	 * @return cowListInt List of common elements
	 */
	cowListInt findCommonElements(const cowListInt& list1, const cowListInt& list2);

	/**
	 * @brief Get three points for fillet creation
	 *
	 * Extracts the three points needed for fillet creation from two edges.
	 *
	 * @param[in] FirstEdge First edge node IDs
	 * @param[in] SecondEdge Second edge node IDs
	 * @param[out] NodesData Output: Three node IDs (intersection + endpoints)
	 * @return bool True if successful, false otherwise
	 */
	bool getThreePointsToFillet(cowListInt FirstEdge, cowListInt SecondEdge, vector<int>& NodesData);

	/**
	 * @brief Create fillet between edges
	 *
	 * Creates a fillet between two sets of edges.
	 *
	 * @param[in] primary_obj Primary object pointer for element association
	 * @param[in] FirstEdgeIDs First edge IDs
	 * @param[in] SecondEdgeIDs Second edge IDs
	 * @param[in] radius Fillet radius
	 * @param[in] numberOfSegments Fillet segment count
	 * @return int Operation status: 0=success, non-zero=error
	 */
	int createFilletByEdges(const ftrPrimaryObject* primary_obj,
		cowListInt FirstEdgeIDs, 
		cowListInt SecondEdgeIDs, 
		double radius,
		int numberOfSegments
	);
	
	/**
	 * @brief Create fillet directly on mesh
	 *
	 * Creates a fillet directly on the mesh between specified edge nodes.
	 *
	 * @param[in] primary_obj Primary object pointer for element association
	 * @param[in] FirstEdgeNodeIDs First edge node IDs
	 * @param[in] SecondEdgeNodeIDs Second edge node IDs
	 * @param[in] radius Fillet radius
	 * @param[in] numberOfSegments Fillet segment count
	 * @return int Operation status: 0=success, non-zero=error
	 */
	int createFilletByMesh(const ftrPrimaryObject* primary_obj,
		cowListInt FirstEdgeNodeIDs,
		cowListInt SecondEdgeNodeIDs,
		double radius,
		int numberOfSegments);

	/**
	 * @brief Create quadrilateral elements from node arrays
	 *
	 * Generates quadrilateral elements from organized node arrays.
	 *
	 * @param[in,out] nextLabel Next element label (updated during creation)
	 * @param[in] NodesIDArray Array of node ID sequences
	 * @param[out] elemNodes Output: Element connectivity
	 * @param[out] elemLabels Output: Element labels
	 * @param[out] elemLabelInSet Output: Element labels in set
	 * @param[out] newElemLabel Output: New element labels
	 */
	void createQuadElements(int& nextLabel,
		cowList<cowListInt> NodesIDArray,
		cowListInt& elemNodes,
		cowListInt& elemLabels,
		cowListInt& elemLabelInSet,
		cowListInt& newElemLabel);

	/**
	 * @brief Create shell from user-defined beam dimensions
	 *
	 * Converts beam elements to shell elements with manual parameter specification.
	 *
	 * @param[in] primary_obj Primary object pointer for element association
	 * @param[in] beamElemIds Beam element IDs to convert
	 * @param[in] beamType Beam profile type
	 * @param[in] height Section height
	 * @param[in] width Section width
	 * @param[in] normal Normal vector
	 * @param[in] merge Flag to merge nodes
	 * @param[in] tolerance Node merging tolerance
	 * @return int Operation status: 0=success, non-zero=error
	 */
	int beamToShellByManual(const ftrPrimaryObject* primary_obj,
		cowListInt beamElemIds,
		BeamTypeEnum beamType,
		double height,
		double width,
		g3dVector normal,
		bool merge,
		double tolerance);

	
	/**
	 * @brief Automatically create shell by extracting beam section parameters
	 *
	 * Automatically converts beam elements to shell elements based on section definitions.
	 *
	 * @param[in] primary_obj Primary object pointer for element association
	 * @param[in] beamElemIds Beam element IDs to convert
	 * @param[in] merge Flag to merge nodes
	 * @param[in] tolerance Node merging tolerance
	 * @param[in] model Model object
	 * @param[in] part Part object
	 * @param[in] modelName Model name
	 * @param[in] partName Part name
	 * @return int Operation status: 0=success, non-zero=error
	 */
	int beamToShellByAuto(const ftrPrimaryObject* primary_obj,
		cowListInt beamElemIds,
		bool merge,
		double tolerance,
		basNewModel& model, ptoKPart& part,
		QString modelName,
		QString partName);

	/**
	 * @brief Extract beam section properties
	 *
	 * Retrieves dimensional properties from a beam profile definition.
	 *
	 * @param[in] tempBeamProfile Beam profile object
	 * @param[out] W Section width
	 * @param[out] H Section height
	 * @param[out] t1 Flange thickness
	 * @param[out] t2 Web thickness
	 * @param[out] l Distance between web and flange
	 * @return int Section type identifier
	 */
	int getBeamSection(const kbpCBeamProfile& tempBeamProfile,
		double& W,
		double& H,
		double& t1,
		double& t2,
		double& l);

	int cornerBracketPositive(const ftrPrimaryObject* primary_obj,
		cowListInt NodeIDs,
		double xHeight,
		double yHeight,
		double xLength,
		double yLength,
		double R);

	int cornerBracketNegative(const ftrPrimaryObject* primary_obj,
		cowListInt NodeIDs);

	int cornerBracketTwoArcs(const ftrPrimaryObject* primary_obj,
		cowListInt NodeIDs,
		double height,
		double length);

	int cornerBracketParabola(const ftrPrimaryObject* primary_obj,
		cowListInt NodeIDs,
		double xHeight,
		double yHeight,
		double xLength,
		double yLength,
		gslPoint circleCenter);

	void getEdgeNodeIdAndCoord(bmeNodeData& nodeData,
		cowList<cowListInt> EdgeNodeIds,
		cowList<EdgeWithCoordinates>& edgeInfo,
		cowListInt& nodeIDsOfAllEdges);

	int createShellByPolygon(const ftrPrimaryObject* primary_obj,
		cowList<cowListInt> EdgeNodeIds,
		cowListInt beamIds,
		double meshSize,
		bool keepBoundary,
		bool merge,
		double tolerance,
		bool isDelete);

	// Split to 2 Quads at selected edge or longest edge
	bool divisionToTwoQuad(cowListInt& elementIds, 
		cowList<str_NODE>& allNewNode, 
		cowList<str_ELEMENT>& allNewElement, 
		const cowList<cowListInt>& edgeNodes = cowList<cowListInt>());
	// Split to 3 Quads at selected node label or id?
	bool divisionToThreeQuad(cowListInt& elementIds, 
		cowList<str_NODE>& allNewNode, 
		cowList<str_ELEMENT>& allNewElement, 
		const cowListInt& nodeIds = cowListInt());
	// Split to 4 Quads, 2x2
	bool divisionToFourQuad(cowListInt& elementIds, 
		cowList<str_NODE>& allNewNode, 
		cowList<str_ELEMENT>& allNewElement);
	// Split to 4 Quads at selected edge or longest edge
	bool divisionToFourQuadAtEdge(cowListInt& elementIds, 
		cowList<str_NODE>& allNewNode, 
		cowList<str_ELEMENT>& allNewElement, 
		const cowList<cowListInt>& edgeNodes = cowList<cowListInt>());

	int breakShell(const ftrPrimaryObject* primary_obj,
		BreakShellTypeEnum type,
		cowListInt elementIds,
		cowListInt nodeIds,
		cowList<cowListInt> edgeIds);

	void modifyBeamElementOrient(const cowListInt& elementIds, OrientDirConst dir, basNewModel& model, ptoKPart& part);
	void modifyBeamElementOffset(const cowListInt& elementIds, basNewModel& model, ptoKPart& part);

	bool calcBeamNormal(const cowListInt& elementIds, 
		cowListInt& beamElementIDs, 
		cowList<g3dVector>& beamNormal);
	
	bool filterBeamElements(const cowListInt& elementIds, cowListInt& beamElementIDs);

	void calcSectionOffset(const kseCSection& tempSection, 
		const kbpCBeamProfileContainer& profiles, 
		double& offsetValue);

	int beamOffset(const ftrPrimaryObject* primary_obj,
		cowListInt elementIds,
		OrientDirConst dir,
		bool aotuAlign,
		bool aotuOffset,
		basNewModel& model, 
		ptoKPart& part);

	int openingMesh(const ftrPrimaryObject* primary_obj,
		cowListInt nodeIds,
		OpeningMeshTypeConst type,
		double radius,
		double height,
		double length,
		int edgeLayer,
		double meshSize,
		double meshRange);

	int meshRefine(const ftrPrimaryObject* primary_obj, 
		cowListInt nodeIds,
		cowListInt elementIds,
		RefinementSizeControlConst type,
		int RefinementDivision,
		double RefinementSize);

	int meshRebuild(const ftrPrimaryObject* primary_obj,
		cowListInt elementIds,
		double meshSize,
		bool isKeepBoundary);

	int adjustNormals(const ftrPrimaryObject* primary_obj,
		cowListInt elementIds,
		int guidElemID);

	bool reverseElements(const cowListInt & allElemIds, int _guidElemId, bool flip = false);

	int cutLine(const ftrPrimaryObject* primary_obj, g3dPoint startPoint, g3dPoint endPoint);

	int checkMeshQuality(
		bool jacobianCheckBox,
	    bool quadWarpageCheckBox,
	    bool aspectRatioCheckBox,
	    bool quadSkewAngleCheckBox,
	    bool quadTaperCheckBox,
	    bool degenerationElementCheckBox,
	    double jacobian,
	    double quadWarpage,
	    double aspectRatio,
	    double quadSkewAngle,
	    double quadTaper,
	    double degenerationElement);

	int displayFailedElements();

	int CreateFringe(QString elementString, QString Value);
	
	int clearContour();

	int toeMeshRefine();

	//int createSet(ftrPrimaryObject& part,
	//	basNewModel& model,
	//	cowListInt IDlist,
	//	QString setName,
	//	bool isNode =true);

	QString createSetName(QString setName);

	bool getAssEntities(g3dPoint startPoint, g3dPoint endPoint, 
		cowListInt& assElemIDs,
		vector<str_ELEMENT>& allAssElements, 
		vector<str_NODE>& allNodes);

#ifdef _WINDOWS
	bool cutLineWithMeshRebuild(const vector<str_ELEMENT> allAssElems, 
		const vector<str_NODE> allAssNodes, 
		g3dPoint startPoint, 
		g3dPoint endPoint, 
		cm2::surfremesh_q4::mesher::data_type& data);

	bool calcInterPoint(cm2::surfremesh_q4::mesher::data_type& data, 
		g3dPoint startPoint, g3dPoint endPoint, 
		vector<Node>& hardNodes, 
		double tol = 1.0e-6);

	bool splitBeamElems(cm2::DoubleMat& pos, 
		cm2::UIntMat& connectB, 
		const vector<Node>& hardNodes, 
		double tol = 1.0e-6);
#endif

	int detachShell(const ftrPrimaryObject* primary_obj,
		cowList<cowListInt> edgeNodeIds);

	int createPlateWithHole(double length,
		double width,
		double radius,
		int nx,
		int ny,
		int nCircle,
		QString enableTriElement
	);

private:

    ftrFeatureList* _feature_list;
    gdyCompositeHitSet _selection_list;


};

#endif