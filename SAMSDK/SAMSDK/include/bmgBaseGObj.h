/* -*- mode: c++ -*- */
#ifndef bmgBaseGObj_h
#define bmgBaseGObj_h

//
// SECTION: System includes
//

//
// Begin local includes
//
#include <g3dTypes.h>
//
// SECTION: Forward declarations
//
class gdrRenderer;
class shpShape;
class bmgContourColor;

//
// SECTION: Class definition
//

class bmgBaseGObj
{
public:

    bmgBaseGObj();

    ~bmgBaseGObj();


    static void GetEye(gdrRenderer& renderer,
        bool reverseFace,
        bool& perspective,
        float& eyeX,
        float& eyeY,
        float& eyeZ
    );

protected:
    static void GetEdges(const shpShape* shp,
        int numEdgePerFilledFace[],
        int nodesPerEdge[][2],
        int faceNodes[][3]
    );
    static void Get2OEdges(const shpShape* shp,
        int numEdgePerFilledFace[],
        int nodesPerEdge[][2],
        int edgeCenter[],
        int faceCenter[],
        int faceNodes[][3]
    );
    static void GetEdges(const shpShape* shp,
        bool useCenter,
        int nodesPerEdge[][2],
        int edgeCenter[],
        int faceNodes[][3]
    );

    void GetFaceCenterWeight(const shpShape* shp,
        float* fCtrWght,
        int* nodesPerFace,
        int order) const;

    void GetCentroidWeight(const shpShape* shp,
        float* ctrWght,
        int order) const;

    void DrawTesselArray(gdrRenderer& renderer,
        g3dPrimitiveEnum ePrim,
        int nStart,
        int nCount,
        int nStartTessel,
        bool useShaded,
        const bmgContourColor* contourMap,
        bool isComplete,
        float* aCoord = 0,
        float* aNorm = 0,
        float* aScalar = 0
    ) const;

    // static Buffer for vertex array
    static const int vecLen;
    static float tCoord[];
    static float tCooRd[];
    static float tNorm[];
    static float tScalar[];
    static float tTensor[][6];
    static unsigned int tColor[];
    static const float squaredMagTol;
    static const unsigned char bmgCutEqualMask[];
    static const unsigned char bmgCutDiffMask[];
    static const unsigned char bmgCutValidMask[];

    /// static values giving the subquads for 4 noded quads
    static const unsigned char bmgSubQuad4[];

    // static values giving the subquads for 6noded (2nd order in x) quads
    static const unsigned char bmgSubQuad6x[];

    /// static values giving the subquads for 6noded (2nd order in y) quads
    static const unsigned char bmgSubQuad6y[];

    /// static values giving the subquads for 9 noded quads
    static const unsigned char bmgSubQuad9[];

    /// static values giving the subquads for 3 noded triangles
    static const unsigned char bmgSubTri1O[];

    /// static values giving the subquads for 6 noded triangles
    static const unsigned char bmgSubTri2O[];

    /// static values giving the subtriangle as a fan for 4 noded quads
    static const unsigned char bmgSubQ4F[];
    /// static values giving the quad normals of the subtriangle quad 4
    static const unsigned char bmgSubQ4N[];
    static const unsigned char bmgSubQ4TN[];

    /// static values giving the subtriangle as a fan for 6 noded quads
    static const unsigned char bmgSubQ6xF[];
    /// static values giving the quad normals of the subtriangle quad 6
    static const unsigned char bmgSubQ6xN[];
    static const unsigned char bmgSubQ6TN[];
    static const unsigned char bmgSubQ6yF[];
    static const unsigned char bmgSubQ6yN[];

    /// static values giving the subtriangle as a fan for 8 noded quads
    static const unsigned char bmgSubQ8F[];
    /// static values giving the quad normals of the subtriangle quad 8
    static const unsigned char bmgSubQ8N[];
    static const unsigned char bmgSubQ8TN[];

    /// static values giving the normals of the subtriangle for triangles 
    static const unsigned char bmgSubT1ON[];
    static const unsigned char bmgSubT2ON[];
    static const unsigned char bmgSubT2OTN[];

    /// static values giving the subtriangle for quads through diagonal 1 or 2
    static const unsigned char bmgSubQuadD1[];
    static const unsigned char bmgSubQuadD2[];

    static int nodesPerEdge[][2];
    static int faceNodes[][3];
    static int edgeCenter[];
    static int faceCenter[];
    static int numEdgePerFace[];
};

#endif  // #ifndef bmgBASEGOBJ_H