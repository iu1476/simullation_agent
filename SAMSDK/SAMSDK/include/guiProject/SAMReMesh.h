/* -*- mode: c++ -*- */
#ifndef SAMReMesh_h
#define SAMReMesh_h

//
// Includes
//

//
// Begin local includes
//
#include <gdyCompositeHitSet.h>
#include <prtFFeature.h>
#include <omuPrimTuple.h>

#include <bmeTypes.h>
#include <bmeMesh.h>
#include <cowList.T>
#include <cowListInt.h>
#include <QVector>
#include <SAMMeshEditTypes.h>

#ifdef _WINDOWS
#include <cm2license.h>
#include <meshtools.h>
#include <surfremesh_q4.h>
#endif

#include <MeshRefineStrucUtils.h>
//
// Forward Declaration
//
class bmeMesh;
class GEOPoint;

using namespace std;

//
// Base class definition
//

// modify by xym on 20240409, not inheriting from the prtFFeature class
//class SAMReMesh : public prtFFeature
class SAMReMesh
{
public:

    // Constructors, Destructor
	SAMReMesh(ftrFeatureList* fl);
	SAMReMesh(const SAMReMesh&);

    virtual ~SAMReMesh();
    virtual void Suppress(bool user_supp = true);
    virtual void Resume();

	void GetAllNodesData(bmeNodeData&, vector<str_NODE>&);
	void GetAllNodesID(bmeNodeData&, cowListInt&);
	void GetAllElementsData(bmeElementData&, cowList<str_ELEMENT>&);
	void GetAllElementsData(bmeElementData&, vector<str_ELEMENT>&);
	void GetElementsNodesID(bmeElementData&elementData, cowListInt elementId, cowListInt& nodeIdInElement);
	bool GetNodeIDAndCoordinates(bmeNodeData&, int, str_NODE&);
	str_NODE GetNodeIDAndCoordinates(bmeNodeData&, int);
	void getNodeIDAndCoordinates(bmeNodeData& nodeData, int id, GEOPoint& point);
	str_NODE GetNodeIDAndCoordinatesForBeamToPlate(bmeNodeData& nodeData, g3dVector Offset, int id);
	
	/**
	 * @class SAMReMesh
	 * @brief Provides remeshing functionality for structural analysis meshes.
	 */

	 /**
	  * @brief Adds a list of new nodes to the node data container with automatically assigned labels.
	  *
	  * This function appends a collection of new nodes to the existing node data, automatically
	  * generating sequential labels starting from the provided label value. The function updates
	  * the label counter to maintain consistency for subsequent operations.
	  *
	  * @param[in,out] nodeData Reference to the target node data container to be modified
	  * @param[in] newNodes List of new node structures containing coordinate data
	  * @param[in,out] Label Starting label for new nodes (will be incremented for each node added)
	  *
	  * @pre newNodes must contain valid node coordinate data
	  * @pre Label should be set to the next available label in the system
	  * @post nodeData will contain the additional nodes with sequentially assigned labels
	  * @post Label will be updated to reflect the next available label after addition
	  *
	  * @see bmeNodeData, str_NODE
	  */
	void addNewNodes(bmeNodeData&, cowList<str_NODE>, int&);
	/**
	 * @brief Adds a list of new nodes to the node data container with specified labels.
	 *
	 * This function appends a collection of new nodes to the existing node data using
	 * explicitly provided labels. The function performs validation to ensure the number
	 * of nodes matches the number of labels provided.
	 *
	 * @param[in,out] nodeData Reference to the target node data container to be modified
	 * @param[in] newNodes List of new node structures containing coordinate data
	 * @param[in] Labels List of integer labels corresponding to each new node
	 *
	 * @return bool True if operation completed successfully, false if node and label counts mismatch
	 *
	 * @pre newNodes and Labels must have identical lengths
	 * @pre Labels must contain unique values not present in nodeData
	 * @post nodeData will contain the additional nodes with specified labels on success
	 *
	 * @note Function will return false without modification if validation fails
	 *
	 * @see bmeNodeData, str_NODE, cowListInt
	 */
	bool addNewNodes(bmeNodeData& nodeData, cowList<str_NODE> newNodes, cowListInt Labels);

	void addNewNodes(bmeNodeData&, int, vector<vector<str_NODE>>, int&);

	void addNewQuadElements(int, vector<cowListInt>, cowListInt&, cowListInt&, cowListInt&, int&);

	/**
	 * @brief Classify edge elements based on intersection with rotation axis
	 *
	 * This function processes input edge elements and classifies them according to their intersection
	 * with the specified rotation axis:
	 * - Edges intersecting the rotation axis are classified as conical edges (may require splitting)
	 * - Edges not intersecting the rotation axis are classified as cylindrical edges
	 *
	 * @param[in] elementNodeIDs Node ID list for each edge element
	 * @param[in] nodeData Reference to node data
	 * @param[in] rotationAxisOrigin Rotation axis starting point
	 * @param[in] rotationAxisEnd Rotation axis ending point
	 * @param[out] coneEdges Output: List of conical edges
	 * @param[out] cylinderEdges Output: List of cylindrical edges
	 * @param[out] originalNodeIds Output: Set of original node IDs
	 * @param[in,out] nextNodeLabel Next available node label (updated if new nodes are added)
	 * @param[in,out] startNodeIndex Starting node index (updated if new nodes are added)
	 * @return bool Processing success status: true=success, false=failure
	 */
	bool classifyEdgesByAxisIntersection(
		const cowList<cowListInt>& elementNodeIDs,
		bmeNodeData& nodeData,
		const gslVector& rotationAxisOrigin,
		const gslVector& rotationAxisEnd,
		cowList <cowList<str_NODE>>& coneEdges,
		cowList <cowList<str_NODE>>& cylinderEdges,
		QVector<int>& originalNodeIds,
		int& nextNodeLabel,
		int& startNodeIndex);

	bool isPointOnLineSegment(gslVector p, gslVector p1, gslVector p2, double epsilon = 1e-9);
	bool doLineAndSegmentIntersect(gslVector, gslVector, gslVector, gslVector, gslVector&);
	
	/**
     * @brief Rotate a point around a specified axis using Rodrigues' rotation formula
     *
	 * This function rotates a given point around a specified axis by a given angle using Rodrigues' rotation formula.
     * The rotation axis is defined by a direction vector (NormalV) and a point on the axis (lineOrigin).
     *
     * ### Rotation Process:
     * 1. **Translate to origin**: Translate the point so that the rotation axis passes through the origin
     *    - PreRotationV = RotationV - lineOrigin
     * 2. **Apply rotation**: Use Rodrigues' rotation formula to rotate the point around the axis:
     *    - rotatedV = PreRotationV * cos(theta) + (NormalV ¡Á PreRotationV) * sin(theta) + NormalV * (NormalV ¡¤ PreRotationV) * (1 - cos(theta))
     * 3. **Translate back**: Translate the rotated point back to the original coordinate system
     *    - finalPoint = rotatedV + lineOrigin
     *
     * ### Mathematical Basis:
     * Rodrigues' rotation formula is given by:
     * 
     * v_rot = v * cos(theta) + (k x v) * sin(theta) + k * (k~v) * (1 - cos(theta))
	 * 
     * Where:
	 * - v is the vector to rotate (PreRotationV)
	 * - k is the unit vector of the rotation axis (NormalV)
     * - theta is the rotation angle (theta)
     *
     * @param[in] RotationV The point to be rotated (as gslVector)
     * @param[in] theta Rotation angle in radians
     * @param[in] NormalV Direction vector of the rotation axis (should be a unit vector)
     * @param[in] lineOrigin A point on the rotation axis
	 * @return str_NODE The rotated point coordinates in a str_NODE structure
     *
     * @note The rotation axis vector (NormalV) should be normalized (unit vector) for correct results
     */
	str_NODE rotatePoint(gslVector RotationV, double theta, gslVector NormalV, gslVector lineOrigin);

	/**
	 * @brief Calculate point coordinates at a specified proportion along a line segment
	 *
	 * Computes the position of a point at a given ratio between two nodes.
	 *
	 * @param[in] startNode Starting node of the segment
	 * @param[in] endNode Ending node of the segment
	 * @param[in] proportion Position ratio (0.0 to 1.0)
	 * @return str_NODE New node with calculated coordinates
	 */
	double calculateDistanceBetweenTwoNodes(const str_NODE& node1, const str_NODE& node2);

	/**
	 * @brief Calculate the perpendicular projection of a point onto a 3D line segment
	 * @param P Target point to be projected
	 * @param A Starting point of the line segment
	 * @param B Ending point of the line segment
	 * @param[out] projectivePoint The calculated projection point coordinates
	 * @param epsilon Tolerance value for floating-point comparisons
	 * @return Position status code:
	 *         -1: Calculation error (no valid projection)
	 *          0: Projection point is outside segment (before A or after B)
	 *          1: Projection point is inside segment (between A and B, excluding endpoints)
	 *          2: Projection point is at segment endpoint (A or B)
	 *          3: Segment degenerated to a point
	 */
	int perpendicularProjection3D(const str_NODE& P,
		const str_NODE& A,
		const str_NODE& B,
		str_NODE& projectivePoint,
		double epsilon = 1e-9);

	/**
	 * @brief Create new node and add to list
	 *
	 * Generates a new node structure and appends it to the specified node list.
	 * Automatically updates node ID reference.
	 *
	 * @param[in,out] nodeId Node ID reference (updated after creation)
	 * @param[in] nodeData Node coordinate data
	 * @param[out] nodeList Target node list for storage
	 */
	str_NODE calculatePointOnLine(const str_NODE& startNode, const str_NODE& endNode,
		double proportion);

	bool intersectXOY(const str_EDGE& beam, double zConstant, str_NODE& intersectionPoint);

	bool intersectYOZ(const str_EDGE& beam, double xConstant, str_NODE& intersectionPoint);

	bool intersectZOX(const str_EDGE& beam, double yConstant, str_NODE& intersectionPoint);

	bool calculateIntersection(const str_EDGE& beam,
		int planeType, double planeValue, str_NODE& intersectionPoint);


	/**
	 * @brief Create new edge and add to list
	 *
	 * Constructs a new edge between two nodes and adds it to the edge list.
	 *
	 * @param[in] startNodeId Starting node ID
	 * @param[in] endNodeId Ending node ID
	 * @param[in] startNode Starting node coordinate data
	 * @param[in] endNode Ending node coordinate data
	 * @param[out] edgeList Target edge list for storage
	 */
	void createAndAddNode(int& nodeId, const str_NODE& nodeData,
		cowList<str_NODE>& nodeList);

	/**
	 * @brief Create new edge and add to list
	 *
	 * Constructs a new edge between two nodes and adds it to the edge list.
	 *
	 * @param[in] startNode Starting node coordinate data and ID
	 * @param[in] endNode Ending node coordinate data and ID
	 * @param[out] edgeList Target edge list for storage
	 */
	void SAMReMesh::createAndAddEdge(const str_NODE& startNode, const str_NODE& endNode,
		cowList<str_EDGE>& edgeList);
	/**
	 * @brief Split edge and create new edges
	 *
	 * Divides an edge into multiple segments and creates corresponding new edges.
	 *
	 * @param[in] originalEdge Original edge to split
	 * @param[in,out] nodeId Node ID reference (updated during creation)
	 * @param[out] newNodes Output: Newly created nodes
	 * @param[out] newEdges Output: Newly created edges
	 * @param[in] numDivisions Number of segments to create
	 */
	void SAMReMesh::splitEdgeAndCreateNewEdges(const str_EDGE& originalEdge,
		int& nodeId, cowList<str_NODE>& newNodes,
		cowList<str_EDGE>& newEdges,
		int numDivisions);

	vector<int> findSingleElements(const vector<int>& vec);

	/**
	 * @brief Determine if a point lies on a line segment in 3D space
	 *
	 * This function checks if a given point lies on a line segment defined by two endpoints.
	 * It uses vector mathematics to determine colinearity and relative position.
	 *
	 * @param[in] node1 Point to test
	 * @param[in] nodeStart Segment start point
	 * @param[in] nodeEnd Segment end point
	 * @return int Position indicator:
	 *         - 0: Not on segment
	 *         - 1: On segment (between endpoints)
	 *         - 2: Coincides with start point
	 *         - 3: Coincides with end point
	 */
	int PointOnSegment(const str_NODE node1, const str_NODE nodeStart, const str_NODE nodeEnd);

	/**
	 * @brief Calculate centroid of a quadrilateral
	 *
	 * Computes the centroid coordinates of a convex quadrilateral by averaging the vertex coordinates.
	 *
	 * ### Implementation Principle:
	 * For convex quadrilaterals, the centroid is calculated as the arithmetic mean of vertex coordinates:
	 * 
	 * centroid_x = (x1 + x2 + x3 + x4) / 4
	 * centroid_y = (y1 + y2 + y3 + y4) / 4
	 * centroid_z = (z1 + z2 + z3 + z4) / 4
	 * 
	 *
	 * @param[in] nodes Four nodes of the quadrilateral (in order)
	 * @param[out] centroid Output: Centroid coordinates
	 * @return bool True if calculation successful, false otherwise
	 */
	bool calculateQuadCentroid(const cowList<str_NODE>& nodes, str_NODE& centroid);
	
	/**
	 * @brief Get mesh elements within fillet range
	 *
	 * Identifies mesh elements within a specified fillet radius range, including boundary elements and nodes.
	 *
	 * @param[in] nodeData Node data
	 * @param[in] LineNodes Three nodes defining fillet (origin, edge1 endpoint, edge2 endpoint)
	 * @param[in] allElementsData All element data
	 * @param[out] rangeElemIDs Output: Element IDs within range
	 * @param[out] rangeElementsData Output: Element data within range
	 * @param[out] rangeNodesData Output: Node data within range
	 * @param[out] localCoord Output: Created local coordinate system
	 * @param[in] tol Tolerance value (default: 1e-6)
	 * @return bool True if operation successful, false otherwise
	 */
	bool GetFilletRange(bmeNodeData& nodeData,
		cowList<str_NODE> LineNodes,
		cowList<str_ELEMENT> allElementsData,
		cowListInt& rangeElemIDs,
		cowList<str_ELEMENT>& rangeElementsData,
		cowList<str_NODE>& rangeNodesData,
		RE_COORDSYS& localCoord,
		double tol = 1e-6);

	/**
	 * @brief Calculate fillet boundary (beam elements)
	 *
	 * Computes boundary beam elements for fillet region, handling intersections between boundary and fillet arc.
	 *
	 * @param[in] nodeData Node data
	 * @param[in] circleNodesData Nodes along fillet arc
	 * @param[in] point Center point
	 * @param[in] boundary Boundary beam elements
	 * @param[out] EdgeVector Output: New beam elements
	 * @param[out] deleteEdges Output: Beam element IDs to delete
	 * @return bool True if operation successful, false otherwise
	 */
	bool CalculateBoundaryOfFilletEdge(bmeNodeData& nodeData,
		cowList<str_NODE> circleNodesData,
		str_NODE point,
		cowList<BeamNode> boundary,
		cowList<BeamNode>& EdgeVector,
		cowListInt& deleteEdges);

	/**
	 * @brief Calculate fillet boundary (general edge elements)
	 *
	 * Computes boundary edge elements for fillet region, handling intersections between boundary and fillet arc.
	 *
	 * @param[in] nodeData Node data
	 * @param[in] circleNodesData Nodes along fillet arc
	 * @param[in] point Center point
	 * @param[in] boundary Boundary edge elements
	 * @param[out] EdgeVector Output: New edge elements
	 * @return bool True if operation successful, false otherwise
	 */
	bool CalculateBoundaryOfFilletElements(bmeNodeData& nodeData,
		cowList<str_NODE> circleNodesData,
		str_NODE point,
		cowList<EdgeNode> boundary,
		cowList<EdgeNode>& EdgeVector);

	/**
	 * @brief Calculate local coordinate system
	 *
	 * Creates a local coordinate system based on selected edges and verifies coplanarity of all points.
	 *
	 * ### Execution Process:
	 * 1. Find two non-collinear edges
	 * 2. Compute Z-axis direction (cross product of two edges)
	 * 3. Create local coordinate system
	 * 4. Verify all points are coplanar
	 *
	 * @param[in] selectEdges Selected edge elements
	 * @param[in] selNodesData Selected node data
	 * @param[out] localCoord Output: Created local coordinate system
	 * @return bool True if all points coplanar, false otherwise
	 */
	bool calculateLocalCoordinates(const cowList<EdgeWithCoordinates> selectEdges,
		const cowList<str_NODE> selNodesData,
		RE_COORDSYS& localCoord);

	/**
	 * @brief Efficiently sort edge segments into continuous closed loop
	 *
	 * Optimizes edge segment sorting using hash tables for improved performance.
	 * Time complexity: O(n)
	 *
	 * @param[in] selectEdges Input edge segments
	 * @param[out] continuousLine Output: Sorted continuous edge segments
	 * @param[out] originalNodeID Output: Start node IDs of sorted edges
	 * @return bool True if sorting successful, false otherwise
	 */
	bool sortSegments(const cowList<EdgeWithCoordinates>& selectEdges,
		cowList<EdgeWithCoordinates>& continuousLine,
		cowListInt& originalNodeID);

	double calculateTriangleArea(str_NODE node1, str_NODE node2, str_NODE node3);

	bool calculateQuadrilateralCentroid(cowList<str_NODE> vertex, str_NODE& centroid);

	bool computedLocalCoord(RE_COORDSYS& localCoord, cowList<str_NODE> nodeList,
		g3dVector NastranBeamN1);

	void calculateWebNode(RE_COORDSYS localCoord,
		str_NODE aEdgeNodes,
		double H,
		int& nodeStartIndex,
		cowListInt& tempNodeArray,
		cowList<str_NODE>& newNode);
	
	/**
	 * @brief Calculate web nodes on rectangular beam geometry
	 *
	 * This function calculates the positions of web nodes on a rectangular beam structure
	 * based on the given parameters. It transforms coordinates between global and local
	 * coordinate systems to position nodes symmetrically along the beam height.
	 *
	 * @param[in] localCoord Local coordinate system of the beam
	 * @param[in] aEdgeNodes Reference node on the beam
	 * @param[in] H Height of the rectangular beam
	 * @param[in,out] nodeStartIndex Starting node index (incremented for each new node)
	 * @param[out] tempNodeArray Output: List of new node indices
	 * @param[out] newNode Output: List of new node data
	 */
	void calculateWebNodeOnRectangular(RE_COORDSYS localCoord,
		str_NODE aEdgeNodes, double H,
		int& nodeStartIndex,
		cowListInt& tempNodeArray,
		cowList<str_NODE>& newNode);

	/**
	 * @brief Calculate plate nodes on T-beam geometry
	 *
	 * This function calculates the positions of plate nodes on a T-beam structure
	 * based on the given parameters. It transforms coordinates between global and
	 * local coordinate systems to position nodes at the top of the beam flange.
	 *
	 * @param[in] localCoord Local coordinate system of the beam
	 * @param[in] Node Reference node on the beam
	 * @param[in] H Height of the T-beam
	 * @param[in] W Width of the plate/flange
	 * @param[in,out] nodeStartIndex Starting node index (incremented for each new node)
	 * @param[out] NodeArray Output: List of new node indices
	 * @param[out] newNode Output: List of new node data
	 */
	void calculatePlateNodeOnTBeam(RE_COORDSYS localCoord,
		str_NODE Node, 
		double H, 
		double W,
		int& nodeStartIndex,
		cowListInt& NodeArray,
		cowList<str_NODE>& newNode);
	
	/**
	 * @brief Calculate plate nodes on L-beam geometry
	 *
	 * This function calculates the positions of plate nodes on an L-beam structure
	 * based on the given parameters. It transforms coordinates between global and
	 * local coordinate systems to position nodes along the flange of the beam.
	 *
	 * @param[in] localCoord Local coordinate system of the beam
	 * @param[in] Node Reference node on the beam
	 * @param[in] H Height of the L-beam
	 * @param[in] W Width of the plate/flange
	 * @param[in,out] nodeStartIndex Starting node index (incremented for each new node)
	 * @param[out] NodeArray Output: List of new node indices
	 * @param[out] newNode Output: List of new node data
	 */
	void calculatePlateNodeOnLBeam(RE_COORDSYS localCoord,
		str_NODE Node,
		double H,
		double W,
		int& nodeStartIndex,
		cowListInt& NodeArray,
		cowList<str_NODE>& newNode);
	
	/**
	 * @brief Calculate web nodes on T-beam geometry
	 *
	 * This function calculates the positions of web nodes on a T-beam structure
	 * based on the given parameters. It transforms coordinates between global and
	 * local coordinate systems to position nodes along the beam height.
	 *
	 * @param[in] localCoord Local coordinate system of the beam
	 * @param[in] aEdgeNodes Reference node on the beam
	 * @param[in] H Height of the T-beam
	 * @param[in] L Distance from beam bottom to plate
	 * @param[in,out] nodeStartIndex Starting node index (incremented for each new node)
	 * @param[out] tempNodeArray Output: List of new node indices
	 * @param[out] newNode Output: List of new node data
	 */
	void calculateWebNode(RE_COORDSYS localCoord, str_NODE aEdgeNodes, double H, double L,
		int& nodeStartIndex, cowListInt& tempNodeArray, cowList<str_NODE>& newNode);	
	
	/**
	 * @brief Calculate plate nodes on T-beam geometry
	 *
	 * This function calculates the positions of plate nodes on a T-beam structure
	 * based on the given parameters. It transforms coordinates between global and
	 * local coordinate systems to accurately position nodes relative to the beam.
	 *
	 * @param[in] localCoord Local coordinate system of the beam
	 * @param[in] Node Reference node on the beam
	 * @param[in] H Height of the T-beam
	 * @param[in] W Width of the plate/flange
	 * @param[in] L Distance from beam bottom to plate
	 * @param[in,out] nodeStartIndex Starting node index (incremented for each new node)
	 * @param[out] tempNodeArray Output: List of new node indices
	 * @param[out] newNode Output: List of new node data
	 */
	void calculatePlateNodeOnTBeam(RE_COORDSYS localCoord, 
		str_NODE Node, 
		double H, 
		double W, 
		double L,
		int& nodeStartIndex, 
		cowListInt& tempNodeArray, 
		cowList<str_NODE>& newNode
	);


	bool createWeb(RE_COORDSYS localCoord, 
		cowList<str_NODE> BeamNodes, 
		int Type, 
		double H, 
		double l,
		int& nodeStartIndex, 
		cowList<str_NODE>& newNode,
		cowList<cowListInt>& nodesArray);
	bool createPlate(RE_COORDSYS localCoord, 
		cowList<str_NODE> BeamNodes,
		int Type, 
		double H, 
		double W,
		double l, 
		int& nodeStartIndex, 
		cowList<str_NODE>& newNode,
		cowList<cowListInt>& nodesArray);

	bool unparallelToPlane(bmeNodeData& nodeData,
		const cowListInt elementNodes,
		gslVector referenceNormal, 
		cowList<str_NODE>& reversedNodes);

	void calculateLocalCoordinateSystem(bmeNodeData& nodeData, cowListInt nodeIDs, RE_COORDSYS& LocalCoord);

#ifdef _WINDOWS
	static bool RebuildMesh(const vector<str_NODE>& nodesData, 
		const vector<str_ELEMENT>& elementsData, 
		bool keepBoundary, 
		double meshSize, 
		cm2::surfremesh_q4::mesher::data_type& data);
	static bool RebuildMesh(vector<vector<int>>& selectedElemToNodeIDs, 
		vector<vector<array<float, 3>>>& selectedElemNodesPos, 
		const vector<vector<int>>& boundEdge, double meshSize, 
		cm2::surfremesh_q4::mesher::data_type& data);
	bool RebuildMesh2(const ftrPrimaryObject* primary_obj, 
		bmeMesh* mesh,
		double meshSize,
		vector<vector<int>>& selectedElemToNodeIDs,
		vector<vector<array<float, 3>>>& selectedElemNodesPos, 
		const vector<vector<int>>& boundEdge, 
		cowListInt& newElemLabel);
#endif

	vector<vector<int>> findCommonEdges(const vector<Edge>& group1, const vector<Edge>& group2);

	bool deleteOldElement(const vector<int>& interElemIDs);
	
	void createNewElements(cowList<cowListInt> NodesIDArray,
		cowListInt& elemNodes,
		cowListInt& ElemLabels,
		cowListInt& EntityIDs,
		int elemLabel);

#ifdef _WINDOWS
	bool createNewElement(const ftrPrimaryObject* primary_obj,
		const cm2::DoubleMat& pos, 
		const cm2::UIntMat& connectM,
		bmeMesh* mesh,
		cowListInt& newElemLabel,
		vector<int>& newElemNodes = vector<int>());
	
	bool createNewElement2(const ftrPrimaryObject* primary_obj, 
		const cm2::DoubleMat& pos, const cm2::UIntMat& connectM, 
		bmeMesh* mesh,
		vector<int>& newElemLabel, 
		vector<int>& newElemNodes = vector<int>());
#endif
	bool createNewNodes(const cowList<str_NODE>& newNodes);
	bool modifyElemConnection(const cowList<str_ELEMENT>& modifiedElems);

	// Detach
	// get associated element ID
	bool getAssociatedElements(const cowList<EdgeWithCoordinates>& selectedEdge, cowList<str_ELEMENT>& assElems, cowListInt& nodeNeedModify);
	// classify based on element connection relationships
	bool classifyElem(const cowList<EdgeWithCoordinates>& selectedEdge, const cowList<str_ELEMENT>& assElems, cowList<cowList<str_ELEMENT>>& elemClassified);
	// detach elements, the first group of elements remains unchanged
	//bool detachMesh(const cowList<EdgeWithCoordinates>& selectedEdge, cowList<str_NODE>& newNode, cowList<cowList<str_ELEMENT>>& elemClassified);
	bool detachMesh(const cowListInt& nodeNeedModify, cowList<str_NODE>& newNode, cowList<cowList<str_ELEMENT>>& elemClassified);
	bool detachMesh(bmeMesh* mesh,const cowList<EdgeWithCoordinates>& selectedEdge, const cowListInt& nodeNeedModify, cowList<str_NODE>& newNode, cowList<str_ELEMENT>& allAssoElems);
	// get intersect edge
	bool getIntersectEdge(const cowList<EdgeNode>& edge1, const cowList<EdgeNode>& edge2, cowList<EdgeNode>& interEdge);


	// get free edge
	bool getFreeEdge(const cowList<str_ELEMENT>& selectedElems, cowList<EdgeNode>& freeEdge);
	static bool getFreeEdge(const vector<str_ELEMENT>& selectedElems, vector<EdgeNode>& freeEdge);

	// get free edge
	bool getAllFreeEdgeAndNode(cowList<EdgeNode>& freeEdge, cowListInt& freeEdgeNodes);

	// modify by xym on 20240530, Improve efficiency by using octree
	bool updateSet(const ftrPrimaryObject* primary_obj,
		const cowListInt& oldElemIDs,
		const cowListInt& newElemLabel,
		bool deleteOldElem = true, 
		bool mergeNodes = true);


	bool updateSet2(const ftrPrimaryObject* primary_obj,
		const cowListInt& oldElemIDs,
		const cowListInt& newElemLabel,
		cowListInt& originalNodeID,
		cowListInt& newNodeID);

	bool mergeNodes(const ftrPrimaryObject* primary_obj, 
		QString modelRange = "entire", 
		const cowListInt& originalNodeID = cowListInt(),
		const cowListInt& newNodeID = cowListInt(),
		double tol = 0.005);

	bool mergeNodes2(const ftrPrimaryObject* primary_obj, 
		QString modelRange, 
		const cowListInt& originalNodeID, 
		const cowListInt& newNodeID = cowListInt(),
		double tol = 0.005);

protected:

	ftrFeatureList* _fl;

public:

    SAMReMesh(const clsReadVisitor&);
    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;

    static typTypeTag      TypeId();
private:
    clsUid m_ClsUid;
};


typedef ftrAccessor<SAMReMesh> SAMReMeshAC;

#endif