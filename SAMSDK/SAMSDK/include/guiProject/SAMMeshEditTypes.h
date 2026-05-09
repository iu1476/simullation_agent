/* -*- mode: c++ -*- */
#ifndef SAMMeshEditTypes_h
#define SAMMeshEditTypes_h

//#include <MeshRefineStrucUtils.h>
#include <algorithm> // for std::swap
#include <cstring>   // for std::memcpy
/**
 * @brief Structure representing a selected beam or edge element
 *
 * This structure stores information about a selected beam or edge element,
 * including its element ID, endpoint node IDs, and a flag indicating whether
 * it's a beam or an edge.
 */
struct SelectedBeamElement
{
	int ElementID;          ///< Unique identifier of the element (-1 indicates uninitialized)
	int Endpoints[2]; ///< List of endpoint node IDs defining the edge or beam element
	bool IsBeam;            ///< Flag indicating if this is a beam (true) or edge (false)

	/**
	 * @brief Default constructor
	 *
	 * Initializes ElementID to -1, Endpoints with two zeros, and IsBeam to true (beam).
	 */
	SelectedBeamElement()
	{
		Endpoints[0] = Endpoints[1] = 0;
		ElementID = -1;
		IsBeam = true;
	}

};

/**
 * @brief Structure representing an edge with node coordinates
 *
 * This structure stores information about an edge defined by two nodes,
 * including their IDs and 3D coordinates. It provides comparison operators
 * that treat edges as undirected (order of nodes doesn't matter).
 */
struct EdgeWithCoordinates
{
	int startNode;          ///< ID of the starting node
	int endNode;            ///< ID of the ending node
	float startNodeXYZ[3];  ///< XYZ coordinates of the starting node
	float endNodeXYZ[3];    ///< XYZ coordinates of the ending node

	/**
	 * @brief Default constructor
	 *
	 * Initializes node IDs to -1 (invalid) and all coordinates to zero.
	 */
	EdgeWithCoordinates()
	{
		startNode = endNode = -1;
		startNodeXYZ[0] = startNodeXYZ[1] = startNodeXYZ[2] = 0;
		endNodeXYZ[0] = endNodeXYZ[1] = endNodeXYZ[2] = 0;
	}

	/**
	 * @brief Swap start and end nodes
	 *
	 * This method swaps the start and end nodes, including their IDs and coordinates.
	 */
	void swapEnds()
	{
		// Swap node IDs
		std::swap(startNode, endNode);

		// Swap coordinates using std::swap for each element
		for (int i = 0; i < 3; i++)
		{
			std::swap(startNodeXYZ[i], endNodeXYZ[i]);
		}
	}

	/**
	 * @brief Create a reversed edge
	 *
	 * This method creates a new edge with start and end nodes swapped.
	 * @return EdgeWithCoordinates The reversed edge
	 */
	EdgeWithCoordinates reversed() const
	{
		EdgeWithCoordinates reversedEdge;
		reversedEdge.startNode = endNode;
		reversedEdge.endNode = startNode;

		// Copy coordinates with start and end swapped
		std::memcpy(reversedEdge.startNodeXYZ, endNodeXYZ, sizeof(endNodeXYZ));
		std::memcpy(reversedEdge.endNodeXYZ, startNodeXYZ, sizeof(startNodeXYZ));

		return reversedEdge;
	}

	/**
	 * @brief Equality comparison operator
	 *
	 * Two edges are considered equal if they connect the same two nodes,
	 * regardless of node order (undirected edge comparison).
	 *
	 * @param other The other EdgeWithCoordinates to compare with
	 * @return true if edges connect the same nodes, false otherwise
	 */
	bool operator== (const EdgeWithCoordinates& other) const
	{
		return (startNode == other.startNode && endNode == other.endNode) ||
			(startNode == other.endNode && endNode == other.startNode);
	}

	/**
	 * @brief Less-than comparison operator
	 *
	 * Provides ordering for edges based on their node IDs. If edges are not
	 * the same (as defined by operator==), orders by startNode value.
	 *
	 * @param other The other EdgeWithCoordinates to compare with
	 * @return true if this edge should be ordered before the other, false otherwise
	 */
	bool operator< (const EdgeWithCoordinates& other) const
	{
		// Check if edges are equivalent
		bool equivalent = (startNode == other.startNode && endNode == other.endNode) ||
			(startNode == other.endNode && endNode == other.startNode);

		// If not equivalent, order by startNode
		return !equivalent && (startNode < other.startNode);
	}

	/**
	 * @brief Greater-than comparison operator
	 *
	 * Provides ordering for edges based on their node IDs. If edges are not
	 * the same (as defined by operator==), orders by startNode value.
	 *
	 * @param other The other EdgeWithCoordinates to compare with
	 * @return true if this edge should be ordered after the other, false otherwise
	 */
	bool operator> (const EdgeWithCoordinates& other) const
	{
		// Check if edges are equivalent
		bool equivalent = (startNode == other.startNode && endNode == other.endNode) ||
			(startNode == other.endNode && endNode == other.startNode);

		// If not equivalent, order by startNode
		return !equivalent && (startNode > other.startNode);
	}
};


struct BeamNode
{
	int startNodeID;
	int endNodeID;
	double edgeLength;
	int elemId;
	BeamNode()
	{
		startNodeID = endNodeID = -1;
		edgeLength = -1;
		elemId = -1;
	}
};

#endif