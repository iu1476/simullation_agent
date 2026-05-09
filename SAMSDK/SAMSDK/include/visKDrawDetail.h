#ifndef visKDrawDetail_h
#define visKDrawDetail_h

// Begin Local Includes
#include <odpCEnums.h>
#include <g3dColorArray.h>
#include <utiCoordCont3D.h>
#include <visKDrawGlyphs.h>

//
// Forward Declarations
class gdrRenderer;
class visKPDOHolder;
class g3dPoint;
class bmeFEMList;
class bmeFEMNodeList;
class bmeFEMElemList;
class bmeFEMFaceList;
class bmeFEMEdgeList;
class bmeElementClass;
class bmgShpUserOptions;
class shpShape;

class visKDrawDetail
{
public:
    static void GetCentroid(int nCoord,
        const int* connect,
        const utiCoordArray3D* baseCoords,
        const utiCoordArray3D* deformedCoords,
        float dMag[3],
        g3dPoint& center,
        float* nodeWeights = 0);
    static void GetCoords(int nCoord,
        const int* connect,
        const utiCoordArray3D* baseCoords,
        const utiCoordArray3D* deformedCoords,
        float dMag[3],
        float shrinkFactor,
        g3dPoint* coords);
    static void GetDiagonalCenter(unsigned int fcidx,
        const shpShape* shape,
        const g3dPoint* coords,
        g3dPoint& d1Center,
        g3dPoint& d2Center,
        g3dPoint& center);

    //Element Detail draw methods (shrink, contour lines, special elements)
    static void DrawWireDetail(gdrRenderer& renderer,
        const visKPDOHolder& parentHolder,
        const bmeFEMList* entityList,
        odpCShpRefinementLevelEnm refineLevel,
        const g3dColor& currentColor,
        g3dElemAttrIndex elemAttrIndex,
        bool probeMode);
    static void DrawFillDetail(gdrRenderer& renderer,
        const visKPDOHolder& parentHolder,
        const bmeFEMList* entityList,
        bool cullBF,
        bool twoSided,
        bool probeMode,
        g3dColor* curColor = 0);
    static void DrawContourDetail(gdrRenderer& renderer,
        const visKPDOHolder& parentHolder,
        const bmeFEMList* entityList,
        bool cullBF,
        bool twoSided,
        bool reverseNormals,
        const g3dColor* noResColor = 0,
        bool shrinkAboutFace = false,
        const bmeMesh* mesh = 0);
    static void ExtrudeContourDetail(gdrRenderer& renderer,
        const visKPDOHolder& parentHolder,
        const bmeFEMEdgeList* edgeList,
        const bmgShpUserOptions& opts,
        bool cullBF,
        bool twoSided);
    static void SweepContourDetail(gdrRenderer& renderer,
        const visKPDOHolder& parentHolder,
        const bmeFEMEdgeList* edgeList,
        const bmgShpUserOptions& opts,
        bool cullBF,
        bool twoSided);
    static void ConnectorContourDetail(gdrRenderer& renderer,
        const visKPDOHolder& parentHolder,
        const bmeFEMElemList* elemList,
        odpCCutModeEnm cutMode,
        const g3dColor* noResColor);
    static void ConnectorProbeDetail(gdrRenderer& renderer,
        const visKPDOHolder& parentHolder,
        const bmeFEMElemList* elemList,
        odpCCutModeEnm cutMode,
        const g3dColor* noResColor);
    static void DrawPointLineDetail(gdrRenderer& renderer,
        const visKPDOHolder& parentHolder,
        const bmeFEMElemList* elemList,
        visKDrawModeEnm drawMode,
        odpCShpRefinementLevelEnm refineLevel,
        const g3dColor& currentColor,
        g3dElemAttrIndex elemAttrIndex,
        odpCCutModeEnm cutMode);
    static void DrawARSDetail(gdrRenderer& renderer,
        const visKPDOHolder& parentHolder,
        const bmeFEMElemList* elemList,
        visKDrawModeEnm drawMode,
        odpCShpRefinementLevelEnm refineLevel,
        const g3dColor& currentColor,
        g3dElemAttrIndex elemAttrIndex);
    static void DrawCaxaWireDetail(gdrRenderer& renderer,
        const visKPDOHolder& parentHolder,
        const bmeFEMEdgeList* edgeList,
        visKDrawModeEnm drawMode,
        odpCShpRefinementLevelEnm refineLevel,
        const g3dColor& currentColor,
        g3dElemAttrIndex elemAttrIndex);
    static void DrawCaxaFillDetail(gdrRenderer& renderer,
        const visKPDOHolder& parentHolder,
        const bmeFEMElemList* elemList,
        const bmeFEMEdgeList* featureEdges,
        visKDrawModeEnm drawMode,
        odpCShpRefinementLevelEnm refineLevel,
        const g3dColor& currentColor,
        g3dElemAttrIndex elemAttrIndex);
    static void SketchElementHighlights(gdrRenderer& sketcher,
        const visKPDOHolder* parentHolder,
        const bmeElementClass& classObj,
        int elemId,
        odpCShpRefinementLevelEnm refinementLevel,
        const utiCoordArray3D* baseCoords,
        const utiCoordArray3D* deformedCoords,
        float* scale);
};

#endif //visKDrawDetail_h
