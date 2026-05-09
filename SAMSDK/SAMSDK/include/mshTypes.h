// msh_Types.h
#ifndef mshTypes_h
#define mshTypes_h

// Begin Local Includes
#include <omuPrimEnum.h>

// End local includes
typedef enum
{
    msh_Internal,    // msh_Node is internal to the mesh
    msh_OnFace,      // msh_Node is on a face of the geometry
    msh_OnEdge,      // msh_Node is on a Coedge of the geometry
    msh_OnVertex,    // msh_Node is on a Vertex of the geometry
    msh_OnBoundary,  // msh_Node is on the boundary of the geometry. 
                 // More specific information is not available
    msh_NotKnown     // topological location of the node is unknown
} mshMeshNodeType;

typedef omuPrimEnum<mshMeshNodeType, 1> mshMeshNodeTypeConst;

typedef enum
{
    msh_BasicSmoothing,       // regular laplacian or isoparametric smoothing
    msh_ControlledSmoothing,  // same as above but move nodes only if element
                              // quality improves
    msh_OptSmoothing
} mshSmoothingMethod;

typedef enum
{
    msh_Laplacian,
    msh_AreaBased
} mshSmoothingAlgorithm;

#endif /* msh_Types_h */
