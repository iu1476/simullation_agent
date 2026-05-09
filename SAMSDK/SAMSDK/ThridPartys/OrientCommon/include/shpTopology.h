/* -*- mode: c++ -*- */
#ifndef shpTopology_h
#define shpTopology_h

//
// Begin local includes

#include <utiCoordCont3D.h>
#include <g3dGeomUtils.h>
#include <g3dXForm.h>
#include <utfResEnum.h>
#include <shpTypes.h>
#include <shpOptions.h>
#include <shpConnectivityTables.h>
#include <shpInterpolationTables.h>

// End local includes
class shpTopology;
class shpOptions;
class LongKey;


typedef void (*reverseFaceFuncPtr)(const shpTopology* topo, int* nodes, int fcIndex);

typedef bool (*shpIntersectFuncPtr)(
    const shpTopology* topo,
    const g3dStorage& l0,
    const g3dStorage& l1,
    const g3dStorage* shapePoints,
    double* t,
    float ghr[][3],
    int& intNumb,
    bool isLineSegment,
    g3dStorage* interPoints);

typedef void (*shpAddExtraPtFuncPtr)(
    g3dStorage*& shapePoints);

//
// SECTION: Class definition
//

class shpTopology
{
public:
    shpTopology(const LongKey& key);
    virtual ~shpTopology();

    // Number of dimensions in element geometry (solid --> 3, shell --> 2)
    int  NumGeometryDimensions() const { return numGeometryDimensions; }

    // Number of spatial dimensions (2d elements --> 2, 3d elements --> 3)
    int  NumSpatialDimensions() const { return numSpatialDimensions; }

    bool Is3DShell() const;
    int  NumNodesPerElem() const { return numNodesPerElem; }
    int  BaseNodesPerElem() const { return baseNodesPerElem; }
    int  NumIntPtsPerElem() const { return numIntPtsPerElem; }
    int  BaseIntPtsPerElem() const { return baseIntPtsPerElem; }
    int  NumFacesPerElem() const { return numFacesPerElem; }

    int  NumEdgesPerFace(const int  faceIndex) const
    {
        return numEdgesPerFace[faceIndex];
    }
    int  NumNodesPerFace(const int  faceIndex) const
    {
        return numNodesPerFace[faceIndex];
    }
    int  NumIntPtsPerFace(const int  faceIndex) const
    {
        return numIntPtsPerFace[faceIndex];
    }
    int  BaseNodesPerFace(const int  faceIndex) const
    {
        return baseNodesPerFace[faceIndex];
    }
    int  NumNodesPerEdge(const int  faceIndex, const int  edgeIndex) const
    {
        return numNodesPerEdge[faceIndex * maxEdgesPerFace + edgeIndex];
    }
    int BaseNodesPerEdge(const int  faceIndex, const int  edgeIndex) const
    {
        return baseNodesPerEdge[faceIndex * maxEdgesPerFace + edgeIndex];
    }

    //void IsoParCentroidLocation(odiC_Vector3dDataArray&) const;

    // Return maximum number of edges/nodes per face for this shape.
    int  MaxNodesPerFace() const { return maxNodesPerFace; }
    int  MaxEdgesPerFace() const { return maxEdgesPerFace; }
    int  MaxNodesPerEdge() const { return maxNodesPerEdge; }
    int  MaxIntPtsPerFace() const { return maxIntPtsPerFace; }

    // Test to see if shape is axisymmetric
    bool IsAxiSymmetric() const { return  isAxiSymmetric; }

    // Test to see if the shape is an interaction
    // (e.g. contact, spring, dashpot)
    // These elements should always be in the face and edgelist.
    bool  IsInteraction() const { return  isInteraction; }

    // Test to see if the shape is made of surface elements
    bool  IsSurface() const { return  isSurface; }

    // Test to see if the shape is made of rigid elements
    bool  IsRigid() const { return (isRigid || isAnalyticalRigidSurface); }

    // Test to see if the shape is ARS
    bool  IsAnalyticalRigidSurface() const { return isAnalyticalRigidSurface; }

    // Test to see if the shape is EULERIAN
    bool IsEulerian() const { return isEulerian; }

    // Test to see if the shape is CGAX*
    bool IsTwistedElement() const { return isTwistedElement; }

    // Test to see if the shape is CAXA*
    bool IsCaxaElement() const { return isCaxaElement; }

    bool IsContinuumShell() const { return isContinuumShell || isCompositeSolid; }
    bool IsCompositeSolid() const { return isCompositeSolid; }
    bool IsCohesive() const { return isCohesive; }
    bool IsGasket() const { return isGasket; }
    bool IsCylindrical() const { return isCylindrical; }

    // Test for sweepable
    bool CanSweep() const { return isSweepable; }

    // Test for extrudable
    bool CanExtrude() const { return isExtrudable; }

    // Test to see if the shape is internal (e.g. rigid surface,
    // surface definition, or contact node set.). This may
    // seem to be the same as IsMutable, but IsMutable may
    // apply to other types of user elements, not just
    // internal elements.
    bool  IsInternal() const { return isInternal; }

    //has results
    bool HasResults() const { return hasResults; }

    // Return interpolation order
    int  InterpOrder()  const { return  interpOrder; }

    // Return flag if integration points are at the nodes
    bool IsNodalIntegration() const { return isNodalIntegration; }

    // Return element connectivity index for given face/edge node index
    int FaceNodeIndex(int  faceIndex, int  nodeIndex) const
    {
        return faceConnectivity[faceIndex * maxNodesPerFace + nodeIndex];
    }

    int EdgeNodeIndex(int  faceIndex, int  edgeIndex, int  nodeIndex) const
    {
        return edgeConnectivity[faceIndex * maxEdgesPerFace * maxNodesPerEdge +
            edgeIndex * maxNodesPerEdge +
            nodeIndex];
    }

    int getFaceIndexByTri(const int* TriNodeIds) const
    {
        int faceIndex;
        for (faceIndex = 0; faceIndex < numFacesPerElem; faceIndex++)
        {
            int times = 0;
            for (int i = 0; i < numNodesPerFace[faceIndex]; ++i)
            {
                for (int j = 0; j < 3; ++j)
                {
                    if (TriNodeIds[j] == faceConnectivity[faceIndex * maxNodesPerFace + i])
                    {
                        times++;
                        break;
                    }
                }

                if (times == 3)
                    return faceIndex;
            }

        }
    }


    //Shape primitive
    shpPrimitiveEnum  PrimitiveShapeEnum() const { return shapePrimitive; }

    void MapEdgeIdToFaceEdge(int edgeId, int& faceIdx, int& edgeIdx) const
    {
        const int* ptr = edgeFaceMapTbl + (edgeId << 1);
        faceIdx = *ptr++;
        edgeIdx = *ptr;
    }

    //Get Node weights for face center 
    const float* GetFcCenterNodeWeights(int fcidx) const
    {
        return faceNdWeights + fcidx * baseNodesPerElem;
    }

    //Get weights for integration points to node
    const float* GetNodeWeights() const
    {
        return nodalWeights;
    }

    //Get weights for integration points to faces
    const float* GetFaceWeights() const
    {
        return faceWeights;
    }

    // Return connectivity of face and edge
    void FaceConnectivity(
        const int* connect,
        int faceIndex,
        int* faceConnect) const;
    void EdgeConnectivity(
        const int* connect,
        int faceIndex,
        int edgeIndex,
        int* edgeConnect) const;

    // Utilities for reversing connectivity
    void  ReverseElemConnectivity(
        int* nodeList) const;

    void  ReverseFaceConnectivity(
        int* nodeList,
        int  faceIndex) const;

    void  ReverseEdgeConnectivity(
        int* nodeList,
        int  faceIndex,
        int  edgeIndex) const;

    // Compute Normals to a given face
    int ComputeFaceNormal(
        const int* faceConnect,
        int faceIndex,
        const utiCoordCont3D& faceNcoord,
        float* X) const;


    // Extrapolate values
    void ExtrapolateToNodes(
        const float* scalar,
        resOutputPositionEnm  position,
        float* extrapValues,
        int nComponent = 1) const
    {
        if (isCaxaElement)
            CaxaExtrapToNodes(scalar, position, extrapValues, nComponent);
        else
            StdExtrapToNodes(scalar, position, extrapValues, nComponent);
    }

    // Accessed by odm_Caxa to get "base class" behavior
    void StdExtrapToNodes(
        const float* scalar,
        resOutputPositionEnm  position,
        float* extrapValues,
        int nComponent) const;

    /*todo
    void ExtrapolateFromFaceIntPtsToFaceNodes(const float  *scalar,
                          float  *extrapValues,
                          int faceId) const;

    // Extrapolate to faces for quilt plotting
    void  ExtrapolateToFaces(
    const float  *scalar,
    res_OutputPositionEnm  position,
    float  *extrapValues,
    int nComponent = 1 ) const;
    */

    // Return the location of the integration points
    void  IntPtCoord(
        const utiCoordCont3D& coord,
        const int* elementConnect,
        utiCoordCont3D& intPtCoord,
        int stack_direction = 3) const;

    // Return the weight-ratio (bodyOp factor) associated with nodes 
    void BodyOp(
        const utiCoordCont3D& coord,
        float* bodyOp) const;

    // Compute centroid of element
    void  Centroid(
        const int* connect,
        const utiCoordCont3D& coord,
        utiCoordCont3D& centroid) const;

    //Get Node weights for centroid
    void GetCenterNodeWeights(
        float* nodeWeights) const;

    g3dXForm ShapeFunctionJacobian(
        const g3dStorage* nodePoints,
        float* ghr) const;

    g3dXForm ShapeFunctionJacobian(
        const g3dPoint* nodePoints,
        float* ghr) const;

    void GetNodeIsoCoords(
        int nodeId,
        float* ghr) const;

    bool LineShapeIntersection(
        const g3dStorage& l0,          // the line's first point
        const g3dStorage& l1,          // the line's last point
        g3dStorage* shapePoints,       // the shape's points
        double* t,              // the parameter of intersection (max 2 values)
        float ghr[][3],         // the param description of the int. points [2]
        int& intNumb,           // the number of intersections
        bool isLineSegment,
        g3dStorage* interPts
    ) const;

    bool FindPointInShape(const g3dStorage& p0,
        const g3dStorage& p1,
        g3dStorage* shpPts,
        float* ghr) const;

    // obtain the nodes weights for the shape function
    void CalculateNodesShapeWeight(
        const float* ghr,
        float* nodesWeight
    ) const;

    float InterpolateResultFromNodes(
        const float* nodeResults,
        const float* ghr,
        float notSuppliedVal) const;

    g3dStorage InterpolatePointFromNodes(
        const g3dStorage* nodePoints,
        const float* ghr) const;

    g3dStorage GetFaceCentroid(
        int fcidx,
        const g3dStorage* nodePoints,
        const int* connect) const;

    g3dPoint GetFaceCentroid(
        int fcidx,
        const g3dPoint* nodePoints,
        const int* connect) const;

    bool FindIsoPointLocation(
        const g3dStorage& basePoint,
        const g3dStorage* nodePoints,
        float* ghr) const;
    bool ShapeFunctionsImpl() const { return hasJacobian; }

    const shpOptions& ShapeOptions() const { return shapeOptions; }

    int NumFaceTriangles() const { return numFaceTriangles; }

    const int* FaceTriangles() const { return faceTriangles; }

    const int* NodePerEdgeTable() const
    {
        return numNodesPerEdge;
    } //[numFacesPerElem][maxNodesPerEdge]
    const int* EdgePerFaceTable() const
    {
        return numEdgesPerFace;
    } //[numFacesPerElem]
    const int* NodePerFaceTable() const
    {
        return numNodesPerFace;
    } //[numFacesPerElem]
    const int* IntPtPerFaceTable() const
    {
        return numIntPtsPerFace;
    } //[numFacesPerElem]
    const int* FaceConnectivityTable() const
    {
        return faceConnectivity;
    } //[numFacesPerElem][maxNodesPerFace]
    const int* EdgeConnectivityTable() const
    {
        return edgeConnectivity;
    } //[numFacesPerElem][maxEdgesPerFace][maxNodesPerEdge]

    const float* IsoNodeLocationTable() const
    {
        return nodeLocations;
    } // [numNodesPerElem][3]

    float dUdGValue(int i, float exi, float eta, float alpha) const;
    float dUdHValue(int i, float exi, float eta, float alpha) const;
    float dUdRValue(int i, float exi, float eta, float alpha) const;
    float shapeFuncValue(int i, float exi, float eta, float alpha) const;

private:

    // sizing for element topology
    int  numGeometryDimensions, numSpatialDimensions; // 8, 2; 12, 3
    int  numNodesPerElem, numIntPtsPerElem; // 16, 4; 20, 5
    int  numFacesPerElem, numFaceTriangles; // 24, 6; 28, 7
    int  maxEdgesPerFace, maxNodesPerFace, maxNodesPerEdge; // 32, 8; 36, 9; 40, 10
    int  maxIntPtsPerFace; // 44, 11
    int  baseNodesPerElem; // 48, 12 differs from numNodes with CAXA/SAXA
    int  baseIntPtsPerElem; // 52, 13 differs from numIntPts with CAXA/SAXA

    // Shape flags
    bool  isAxiSymmetric, isInteraction, isInternal; // 56, 57, 58
    bool  isSurface, isRigid, hasResults; // 59, 60, 61
    bool  isAnalyticalRigidSurface; // 62
    bool  isEulerian; // 63
    bool  isTwistedElement; // 64
    bool  isCaxaElement; // 65
    bool  isContinuumShell; // 66
    bool  isCompositeSolid; // 67
    bool  isCohesive; // 68
    bool  isGasket; // 69
    bool  isCylindrical; // 70
    bool  isNodalIntegration; // 71
    bool  isSweepable, isExtrudable; // 72, 73
    int  interpOrder; // 76, 19

    shpPrimitiveEnum shapePrimitive; // 80, 20

    //
    // Pointers to integer tables for connectivity based information
    //
    const int* baseNodesPerEdge; // 88, 11 [numFacesPerElem][maxNodesPerEdge]
    const int* numNodesPerEdge; // 96, 12 [numFacesPerElem][maxNodesPerEdge]
    const int* numEdgesPerFace; // 104, 13 [numFacesPerElem]
    const int* baseNodesPerFace; // 112, 14 [numFacesPerElem]
    const int* numNodesPerFace; // 120, 15 [numFacesPerElem]
    const int* numIntPtsPerFace;  // 128, 16 [numFacesPerElem]
    const int* faceConnectivity;// 136, 17 [numFacesPerElem][maxNodesPerFace]
    const int* edgeConnectivity;// 144, 18 [numFacesPerElem][maxEdgesPerFace][maxNodesPerEdge]
    const int* faceTriangles; // 152, 19 [numFaceTriangles][3]

    const int* reverseConnectivity; // 160, 20
    const int* edgeFaceMapTbl; // 168, 21


    // Pointers to tables for interpolation/extrapolation weights
    const float* nodalWeights; // 176, 22 [numNodesPerElem][numIntPtsPerElem]
    const float* faceWeights;  // 184, 23 [numFacesPerElem][numIntPtsPerElem]

    // these tables are calculated upon instantiation
    float* intPtWeights; // 192, 24 [numIntPtsPerElem][numNodesPerElem]
    float* faceNdWeights; // 200, 25 [numFacesPerElem][baseNodesPerElem]

    // Pointers to tables for isoparametric locations
    const float* intPtLocations; // 208, 26 [numIntPtsPerElem][3]
    const float* centroidLocations; // 216, 27 [3]
    const float* nodeLocations; // 224, 28 [numNodesPerElem][3]
    const float* fcCenterLocations; // 232, 29 [numFacesPerElem][3]

    // table of function pointers for shape functions
    const funcPtr* shapeFuncs; // 240, 30
    bool  hasJacobian; // 248
    const funcPtr* dUdGFuncs; // 256, 32 derivitive shape functions
    const funcPtr* dUdHFuncs; // 264, 33
    const funcPtr* dUdRFuncs; // 272, 34
    bodyOpPtr bodyOpFunc; // 280, 35
    TangentFuncPtr faceTanFunc; // 288, 36
    shpOptions shapeOptions; // 296
    reverseFaceFuncPtr reverseFaceFunc; // 336, 42
    shpIntersectFuncPtr shpIntersectFunc; // 344, 43
    shpAddExtraPtFuncPtr shpAddExtraPtFunc; // 352, 44

    //tmp holders for composite solid tables that are computed on instantiation
    //based on quad tables and the stack direction
    float* csNodalWeights; // 360, 45
    float* csFaceWeights; // 368, 46
    float* csIntPtLocations; // 376, 47


    //overload ExtrapolateToNodes function without requiring
    //complicated derived classes
    void CaxaExtrapToNodes(
        const float* scalar,
        resOutputPositionEnm  position,
        float* extrapValues,
        int nComponent) const;

    /* todo
    void GetNodalValueFromIntPlanes( float theta,
                                     const odiC_ScalarDataArray  *scalar,
                                     float *extrapValues,
                     int nComponent ) const;
    */
    void GetNeighbourPlaneIndex(float theta, int& index1, int& index2) const;
};

#endif // #ifndef shpTopology_h