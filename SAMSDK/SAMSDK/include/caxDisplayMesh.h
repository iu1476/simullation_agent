/* -*- mode: c++ -*- */
#ifndef caxDisplayMesh_h
#define caxDisplayMesh_h

// Begin local includes
#include <caxConstants.h>
#include <caxStruct.h>
#include <caxEnum.h>
// End local includes

extern "C" 
{

    struct caxDisplayMesh 
    {

        /// node info
        int numNodes;

        float* coords;      // coordinates of node
        float* normals;     // face normal at node

        /// u,v parameters of the node. 3rd coord is 1 for surface node,
        /// 0 for edge, -1 for vtx 
        int* is_singular; /// boolean - is node at singular point of face
        float* uv_params;

        /// element info
        int numElements; ///< number of elements
        int* elemNodes;   // connectivity of element

        /// edge info - for edge display mesh
        int numEdges; ///< number of edges
        int* numNodesPerEdge; ///< number of nodes per edge
        int** edgeNodes; ///< edge nodes
        void** coedges;///< coedges

        /// general mesh info
        int point_inside_found;  ///< if point_inside has been calculated
        int has_singular_points; ///< flag for singular points
        caxPoint point_inside;  ///< internal point
        int mesh_complete;       ///< FALSE if some elements are missing
        double mesh_area;        ///< Cached for performance reasons

        //Native Node info
        caxParentType* _parent_type;    ///< type of geometric entity
        void** _parent_geom;             ///< pointer to gml geometric entity
        double* _curve_param;            ///< curve parameter (if the node lies on an edge)
    };

    ///  Initialize the displaymesh structure
    void caxDisplayMesh_Init(caxDisplayMesh* mesh, ///< mesh to initialize
        int numNodes,///< number of nodes 
        int numElements,///< number of elements
        int numEdges,///< number of edges
        bool initEdgeData = true);

    ///  Set the data associated with nodes and elements
    void caxDisplayMesh_InitNodeElementData(
        caxDisplayMesh* mesh, ///< mesh to initialize
        int numNodes,///< number of nodes 
        int numElements);///< number of elements

    ///  Initialize only the data associated with edges
    void caxDisplayMesh_InitEdgeData(
        caxDisplayMesh* mesh, ///< mesh to initialize
        int numEdges);///< number of edges

    /// Initializes the edge related data with the given info
    void caxDisplayMesh_SetEdgeData(caxDisplayMesh* mesh,///< caxDisplayMesh to initialize
        int edgeNumber, ///< edge number
        int numEdgeNodes,///< number of nodes on edge
        void* coedgePtr ///< coedge
    );

    /// Deletes the whole mesh
    void caxDisplayMesh_Delete(caxDisplayMesh* mesh ///< caxDisplayMesh to delete
    );

    /// Set the connectivity of the specified element
    void caxDisplayMesh_SetElement(caxDisplayMesh* mesh, ///< caxDisplayMesh
        int elementId, ///< element id 
        int node0, ///< node 1
        int node1, ///< node 2
        int node2  ///< node 3
    );

    /// Set the data for the specified node
    void caxDisplayMesh_SetNode(caxDisplayMesh* mesh,///< caxDisplayMesh
        int nodeId,///< node id 
        caxPoint* coords,///< node coordinates
        caxVector* normal, ///< normal at node
        caxPoint* uv_params ///< u and v param at node
    );

    /// Add a new node to the mesh - very inefficient to call this    
    void caxDisplayMesh_AddNode(caxDisplayMesh* mesh, ///< caxDisplayMesh
        caxPoint* coords,     ///< node coordinates
        caxVector* normal,    ///< normal at node
        caxPoint* uv_params   ///< u and v param at node
    );

    /// Add a new element to the mesh - very inefficient to call this
    void caxDisplayMesh_AddElement(caxDisplayMesh* mesh, ///< caxDisplayMesh 
        int node1Id, ///< node 1
        int node2Id, ///< node 2
        int node3Id  ///< node 3
    );


    /// finds if the specified node is internal to a face (not on edge of face)
    bool caxDisplayMesh_IsNodeInterior(caxDisplayMesh* node,///< caxDisplayMesh 
        int nodeId ///< node to check
    );

    /// finds the centroid of the specified element
    caxPoint caxDisplayMesh_GetElementCentroid(caxDisplayMesh* mesh, ///< caxDisplayMesh
        int elementId ///< node ID 
    );

    /// Finds coordinates of the nodes of the specifid element
    void caxDisplayMesh_GetElementInfo(caxDisplayMesh* mesh, ///< caxDisplayMesh
        int elementId, ///< element ID 
        caxPoint* pnt1, ///< coordinates at first node
        caxPoint* pnt2, ///< coordinates at second node
        caxPoint* pnt3  ///< coordinates at third node
    );

    /// finds the area of the specified element
    double caxDisplayMesh_GetElementArea(caxDisplayMesh* mesh, ///< caxDisplayMesh
        int elementId ///< element ID
    );

    /// finds if the area of the mesh is greater than the given area
    int caxDisplayMesh_AreaGreaterThan(caxDisplayMesh* mesh, ///< caxDisplayMesh
        double small_area ///< area to compare with
    );

    /// finds the area of the whole mesh
    double caxDisplayMesh_GetArea(caxDisplayMesh* mesh);

    /// make a deep copy of the display mesh
    caxDisplayMesh* caxDisplayMesh_Copy(caxDisplayMesh* mesh, ///< mesh to copy
        int copyCoedgePointers ///< flag for copying coedges
    );

    //// Adds the cax DisplayMeshs 
    caxDisplayMesh* caxDisplayMesh_AddMeshes(caxVoidArray* meshes);

    /// finds the index of the edge that matches the coedge pointer
    int caxDisplayMesh_FindEdge(caxDisplayMesh* mesh, void* coedgePtr);

    /// Gets edge nodes
    void caxDisplayMesh_GetEdgeNodes(caxDisplayMesh* mesh, void* coedgePtr,
        caxIntArray& nodeIds);

    /// add nodes from one edge to another
    void caxDisplayMesh_AddEdgeNodes(caxDisplayMesh* mesh,
        int fromEdgeIndex,
        int toEdgeIndex);

    /// set the coedges on the display edges in the edge array of the mesh using
    /// the input list of coedges.
    void caxDisplayMesh_ResetCoedges(caxDisplayMesh* mesh,
        caxENTITY_LIST* coedges);

    /// marks nodes as singular if they are
    void caxDisplayMesh_MarkSingularNodes(caxDisplayMesh* mesh,
        double value, int coord,
        double tolerance);
}

/// returns interior points only
int caxDisplayMeshGetInteriorNodes(caxDisplayMesh* mesh,
    caxPointArray& iNodes);

/// returns element centroids
int caxDisplayMeshGetCentroidPoints(caxDisplayMesh* mesh,
    caxPointArray& iNodes);

#endif // caxDisplayMesh_h