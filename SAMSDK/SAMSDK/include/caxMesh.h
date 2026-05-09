/* -*- mode: c++ -*- */
#ifndef caxMesh_h
#define caxMesh_h

// Begin local includes
#include <caxDisplayMesh.h>
// End local includes

extern "C" {

    ///  Initialize the displaymesh structure
    void caxMesh_Init(caxDisplayMesh* mesh, ///< caxDisplayMesh to initialize
        int numNodes,          ///< number of nodes
        int numElements,       ///< number of elements
        int numEdges,          ///< number of edges
        bool initEdgeData = true
    );

    /// Deletes the whole mesh data
    void caxMesh_Delete(caxDisplayMesh* mesh ///< caxDisplayMesh to delete
    );

    /// Set the connectivity of the specified element
    void caxMesh_SetElement(caxDisplayMesh* mesh, ///< caxDisplayMesh 
        int elementId,         ///< element id  
        int node0,             ///< node 1 
        int node1,             ///< node 2
        int node2              ///< node 3
    );

    /// Set the data for the specified node
    void caxMesh_SetNode(caxDisplayMesh* mesh,///< caxDisplayMesh
        int nodeId,           ///< node id  
        caxPoint* coords,    ///< node coordinates
        caxVector* normal,   ///< normal at node
        caxPoint* uv_params  ///< u and v param at node
    );

    /// Set the data for the specified node 
    void caxMesh_SetNativeNode(caxDisplayMesh* mesh,///< caxDisplayMesh
        int nodeId,           ///< node id
        caxPoint* coords,    ///< node coordinates
        caxVector* normal,   ///< normal at node
        caxPoint* uv_params, ///< u and v param at node
        caxParentType parTyp,///< parent type of node
        void* _par_geom,      ///< parent geometry of node
        double* param         ///< parameter on edge 
    );

    /// Add a new element to the mesh - very inefficient to call this
    void caxMesh_AddElement(caxDisplayMesh* mesh,  ///< caxDisplayMesh 
        int node1Id,            ///< node 1
        int node2Id,            ///< node 2
        int node3Id             ///< node 3
    );

    /// Add a new node to the mesh - very inefficient to call this    
    void caxMesh_AddNode(caxDisplayMesh* mesh, ///< caxDisplayMesh
        caxPoint* coords,     ///< node coordinates
        caxVector* normal,    ///< normal at node
        caxPoint* uv_params   ///< u and v param at node
    );

    /// Add a new node type to the mesh - very inefficient to call this    
    void caxMesh_AddNativeNode(caxDisplayMesh* mesh, ///< caxDisplayMesh
        caxPoint* coords,     ///< node coordinates
        caxVector* normal,    ///< normal at node
        caxPoint* uv_params1, ///< u and v param at node
        caxParentType parTyp, ///< parent type of node
        void* _par_geom,       ///< parent geometry of node
        double* param          ///< parameter on edge 
    );

    /// Get node info for the given node number
    int caxMesh_GetNativeNode(const caxDisplayMesh* mesh, ///< caxDisplayMesh
        int nodeNum,                 ///< given node number
        caxPoint* coords,           ///< output node coordinates
        caxVector* normal,          ///< output normal at node
        caxPoint* uv_params1,       ///< output uv param at node
        caxParentType* parTyp,      ///< output node parent type
        void** _par_geom,            ///< output node parent geometry
        double* param                ///< output parameter on edge
    );

    /// Finds coordinates of the nodes of the specifid element
    void caxMesh_GetElementInfo(caxDisplayMesh* mesh, ///< caxDisplayMesh
        int elementId,          ///< element ID 
        caxPoint* pnt1,        ///< coordinates at first node
        caxPoint* pnt2,        ///< coordinates at second node
        caxPoint* pnt3         ///< coordinates at third node
    );

    /// make a deep copy of the display mesh
    caxDisplayMesh* caxMesh_Copy(caxDisplayMesh* input,///< mesh to copy
        int copyCoedgePointers ///< flag for copying coedges
    );

    /// Adds the cax DisplayMeshs 
    caxDisplayMesh* caxMesh_AddMeshes(caxVoidArray* meshes);

    /// Set the node ID at the given index for the given element
    void caxMesh_SetNodeIdAtElemIdIndex(caxDisplayMesh* mesh, ///< caxDisplayMesh
        int elemId,            ///< element ID
        int index,             ///< index 
        int nodeId             ///< node ID to set 
    );

    /// Get the node IDs of the given element 
    int caxMesh_GetElementIds(const caxDisplayMesh* mesh, ///< caxDisplayMesh 
        int elmId,                   ///< element ID
        int* pId1,                   ///< node1 ID
        int* pId2,                   ///< node2 ID
        int* pId3                    ///< node3 ID
    );

    /// Get the node at give index
    int caxMesh_GetNode(const caxDisplayMesh* mesh, ///< caxDisplayMesh 
        int nodeNum,                 ///< node index
        caxPoint* coords            ///< node coordinates at given index
    );

}

#endif // caxMesh_h