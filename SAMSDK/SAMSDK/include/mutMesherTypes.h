/* -*- mode: c++ -*- */
#ifndef mutMesherTypes_h
#define mutMesherTypes_h

// Begin local includes


// ************************************************
// THESE ARE THREE TOLERANCES USED IN AUTOMESHING
// ************************************************

// Tolerance indicating how much the angle between two neigboring
// edges can be away from 180 and still to combine the edges into
// a single side.
// tol for convex angles
const double mutANGULAR_TOL_CNVX = 60.0;

// tol for concave angles
const double mutANGULAR_TOL_CNCV = 36.0;

// Tolerance indicating whether a given coedge geometry is too concave.
// The tolerance mesures the angle between a vector from start vertex
// to the end vertex of the coedge and a vector between the start vertex
// and the mid-point (in parametric space along the edge. 
const double mutEDGE_CNCV_TOL = 100.0;







typedef enum
{
    mutMCNode,
    mutMCElement,
    mutMCElementEdge,
    mutMCElementFace,
    mutMCDiscreteVertex,
    mutMCDiscreteCoedge,
    mutMCDiscreteFace,
    mutMCDiscreteCell,
    mutMCElementNormal
} mutMeshCompType;


//
// Classification of angles into convex, concave or flat.
//

typedef enum
{
    mutMConvex,
    mutMFlat,
    mutMConcave
} mutAngleType;



//  The following EdgeDensity types are supported:
//
//    - mutUNDEF    : not defined yet. 
//    - mutUNIFORM  : uniform element size.
//    - mutGEOMETRIC: Geometric distribution of element size
//    - mutALGEBRAIC: Algebraic distribution of element size
//    - mutEXPLICIT : Distribution defined explicitly. That is, the parametric
//                 value of the nodes along the edge is defined.
//                 Explicit distribution is not implemented yet.
//

typedef enum
{
    mutUNIFORM = 0, 
    mutGEOMETRIC, 
    mutALGEBRAIC, 
    mutEXPLICIT, 
    mutUNDEF
} mutEdgeDensityType;



// Define a type for allowing the seeding of
// an edge to be expressed as gml_FIXED or VARIABLE

typedef enum
{
    mutFLOOR_BOUNDED,
    mutADJUSTABLE,
    mutNON_ADJUSTABLE
} mutEdgeDensityStatus;



typedef enum
{
    MR_Rectanular,
    mutMR_MidPt2D,
    mutMR_AutoMA,
    mutMR_MidPt3D,
    mutMR_Sweep,
    mutMR_Revolve,
    mutMR_Hexhedral,
    mutMR_Unknown
} mutMR_Rectanular;

    
// typedef for the order of the mesh
//   
//  - mutMeshFirstOrder:   Mesh with linear elements. Nodes are located only 
//                      at element vertices
//  - mutMeshSecondOrder:  Mesh with quadratic elements. Nodes are located 
//                      at element vertices and mid-side of edges
//  - mutMeshSecondOrderI: This applicable only to qaud element. It is a mesh
//                      with nine-noded quads. That is, a second order quad
//                      with additional node at its center.
//  - mutMeshMixedOrder:   Mesh of mixed order elements.

typedef enum
{
    mutMeshFirstOrder,
    mutMeshSecondOrder,
    mutMeshSecondOrderI,
    mutMeshMixedOrder
} mutMeshOrderType;


//
//  Flags to indicate basic mesh Transition Type
//      mutNoTransition: 
//            Uniform n x n grid of quads or n x n x n of hexs
//      mutQuadHexTransition:
//            Non-regular mesh pattern (i.e., not a grid) containing 
//            only quads or hexahedral.
//      mutTriPrismTransition:
//            Non-regular mesh pattern (i.e., not a grid) that may contain 
//            some triangular or prism elements.
//
//

typedef enum
{
    mutNoTransition,
    mutQuadHexTransition,
    mutTriPrismTransition
} mutMeshTransitionType;



// typedef for the type of 1D elements
//
//  - mutMeshElemLineFO: 1D First order element
//  - mutMeshElemLineSO: 1D second order element
typedef enum
{
    mutMeshElemLineFO,
    mutMeshElemLineSO
} mutMeshElement1DType;




// typedef for the type of 2D elements
//
//  - mutMeshElemQuadFO: First order quadrilateral element 
//  - mutMeshElemQuadSO: Second order quadrilateral element 
//  - mutMeshElemQuadSOI: Second order quadrilateral element with an internal node 
//  - mutMeshElemTriFO:  First order triangular element 
//  - mutMeshElemTriSO:  Second order triangular element
//  - mutMeshElemColTriFO: First order collapsed quadrilateral element 
//  - mutMeshElemColTriSO: Second order collapsed quadrilateral element 

typedef enum
{
    mutMeshElemQuadFO,
    mutMeshElemQuadSO,
    mutMeshElemQuadSOI,
    mutMeshElemTriFO,
    mutMeshElemTriSO,
    mutMeshElemColTriFO,
    mutMeshElemColTriSO
} mutMeshElement2DType;


// typedef for the type of 3D elements
//
//  - mutMeshElemHexaFO:    First order hexahedral element  
//  - mutMeshElemHexaSO:    Second order hexahedral element 
//  - mutMeshElemPrismFO:   First order triangular prism element
//  - mutMeshElemPrismSO:   Second order triangular prism element
//  - mutMeshElemColPrismFO: First order collapsed triangular prism element 
//  - mutMeshElemColPrismSO: Second order collapsed triangular prism element
//  - mutMeshElemTetFO:     First order tetrahedral element  
//  - mutMeshElemTetSO:     Second order tetrahedral element
//  - mutMeshElemColTetFO:  First order collapsed tetrahedral element 
//  - mutMeshElemColTetSO:   Second order collapsed tetrahedral element

typedef enum
{
    mutMeshElemHexaFO,   
    mutMeshElemHexaSO,
    mutMeshElemPrismFO,
    mutMeshElemPrismSO,
    mutMeshElemColPrismFO,
    mutMeshElemColPrismSO,
    mutMeshElemTetFO,
    mutMeshElemTetSO,
    mutMeshElemColTetFO,
    mutMeshElemColTetSO
} mutMeshElement3DType;





//
// the following describes the three possible techniques for merging meshes
//
// - mutMIntegerSpace: Merging is done by traversing the mesh and geometry
//                  topology. Nodal coordinates are not compared
// - mutMRealSpaceTopBased: Merging is done by travsring the Brep (i.e.,
//                  the geometry). Nodal coordinates are compared along
//                  common geometric entities.
// - mutMRealSpace:    Merging is done by comparing coordinates. If possible
//                  the node type is used.
//
typedef enum
{
    mutMIntegerSpace,
    mutMRealSpaceTopBased,
    mutMRealSpace
} mutMeshMergingTechnique;




//
//    A MappableRg2D can be of one of the following types
//        - mutUniform2D  :    number of nodes is the same on opposite sides.
//        - mutQuasiUniform2D: number of nodes is the same on one set of opposite 
//                          sides and differ by one on the other set.
//        - mutOneWayTransition2D: number of nodes is the same on one set of 
//                          opposite sides and differ by more 
//                          than one on the other set of opposite sides.
//        - mutTwoWayTransition2D: number of nodes is different on both sets 
//                          of opposite sides.
//

typedef enum
{
    mutUnknownTransition2D,
    mutUniform2D,
    mutQuasiUniform2D,
    mutOneWayTransition2D, 
    mutTwoWayTransition2D
}mutMeshTransitionType2D;


typedef enum 
{
    mutHKS_CIRC_CONE,
    mutHKS_CIRC_CYL,
    mutHKS_CYLLIPSE, 
    mutHKS_CONIPSE,
    mutHKS_DOUGHNUT, 
    mutHKS_APPLE, 
    mutHKS_LEMON, 
    HKS_VORTEX, 
    mutHKS_OTHER_TYPE
} mutExplicitSurfType ;


typedef enum
{
    mutADC,             // Angular Deviation Criteria
    mutSAC,             // Small Angle Criteria
    mutLAC,             // Large Angle Criteria
    mutARC,             // Aspect Ratio Criteria
    mutSFC,             // Shape Factor Criteria
    mutAAC              // All Available Criteria
} mutMQMType;


enum mutBasicElementShape
{
    mutUnknownShape=0,
    mutHexShape,
    mutTetShape,
    mutWedgeShape,
    mutQuadShape,
    mutTriShape,
    mutLineShape,
    mutPointShape
};

#endif  // #ifdef mutMesherTypes_h
