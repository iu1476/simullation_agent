#ifndef visKDrawGlyphs_h
#define visKDrawGlyphs_h

// Begin Local Includes
#include <utiCoordCont3D.h>
#include <visKPDOHolder.h>

//
// Forward Declarations
class gdrRenderer;
class visKPDOHolder;
class bmeFEMList;
class bmeFEMNodeList;
class bmeFEMElemList;
class bmeFEMEdgeList;
class bmeMesh;
class bmgCutField;
class odpCCommonCTX;
typedef float odmVector[3];

enum visKElemGlyphEnm 
{
    visK_FORSOLID,
    visK_FORSHELL,
    visK_FOR2D,
    visK_FORLINE
};

enum visKDrawModeEnm 
{
    visK_DRAWWIRE,
    visK_DRAWHIDDEN,
    visK_DRAWFILLED,
    visK_DRAWCONTOUR,
    visK_DRAWPROBE,
    visK_DRAWEDGES                 // Edges on top of Filled
};


class visKDrawGlyphs
{
public:

    //label functions
    static void DrawNodes(gdrRenderer& renderer,
        const visKPDOHolder& parentHolder,
        const bmeFEMNodeList* nodeList,
        visKDrawModeEnm drawMode,
        const odpCCommonCTX& ctx);
    static void DrawElemLabels(gdrRenderer& renderer,
        const visKPDOHolder& parentHolder,
        const bmeFEMList* entityList,
        visKElemGlyphEnm labelEnum,
        int numLoops = 1,
        int region = 0);

    static void DrawCriticalPlyLabels(gdrRenderer& renderer,
        const visKPDOHolder& parentHolder,
        const bmeFEMList* entityList,
        visKElemGlyphEnm labelEnum,
        int numLoops = 1,
        int region = 0);
    static void DrawFreeBodyDiagram(gdrRenderer& renderer,
        const visKPDOHolder& parentHolder,
        const odmVector& resultantforce,
        const odmVector& resultantmoment,
        const odmVector& comp1force,
        const odmVector& comp2force,
        const odmVector& comp3force,
        const odmVector& comp1moment,
        const odmVector& comp2moment,
        const odmVector& comp3moment,
        const odmVector& centroid,
        const odmVector& origCentroid,
        float maxForceInModel,
        float maxMomentInModel,
        g3dPoint& bBoxMin,
        g3dPoint& bBoxMax,
        int iteration,
        float factor = 1.0f,
        bool suppressZeroMarker = false);
    static void DrawHeatFlowRate(gdrRenderer& renderer,
        const visKPDOHolder& parentHolder,
        float heatFlowRate,
        const odmVector& centroid,
        float factor = 1.0);

    static void DrawElemNormals(gdrRenderer& renderer,
        const visKPDOHolder& parentHolder,
        const bmeFEMList* entityList,
        visKElemGlyphEnm labelEnum);

    static void DrawSurfNormals(gdrRenderer& renderer,
        const visKPDOHolder& parentHolder,
        const bmeFEMList* entityList,
        visKElemGlyphEnm labelEnum,
        bool checkDoubleSidedness = false,
        bool allowFaceSurface = true);

    //Symbol plots
    static void DrawNodeResSymbols(gdrRenderer& renderer,
        const visKPDOHolder& parentHolder,
        const bmeFEMNodeList* nodeList);
    static void DrawElemResSymbols(gdrRenderer& renderer,
        const visKPDOHolder& parentHolder,
        const bmeFEMList* entityList);
    static void DrawNodeSurfResSymbols(gdrRenderer& renderer,
        const visKPDOHolder& parentHolder,
        const bmeFEMList* entityList);
    static void DrawElemFaceResSymbols(gdrRenderer& renderer,
        const visKPDOHolder& parentHolder,
        const bmeFEMList* entityList);
    static void DrawOrientations(gdrRenderer& renderer,
        const visKPDOHolder& parentHolder,
        const bmeFEMList* entityList);
    static void DrawNodalOrientations(gdrRenderer& renderer,
        const visKPDOHolder& parentHolder,
        const bmeFEMNodeList* nodeList);
    static void DrawTickmarks(gdrRenderer& renderer,
        const visKPDOHolder& parentHolder,
        const bmeFEMEdgeList* edgeList,
        visKElemGlyphEnm tickEnum);
    static void SketchNodeHighlights(gdrRenderer& sketcher,
        const visKPDOHolder* pdoHolder,
        int nodeId,
        const bmeMesh& mesh,
        float* scale);
    static float AcquireScaleFactor(gdrRenderer& renderer,
        const visKPDOHolder& parentHolder,
        float arrowLength,
        const g3dPoint& point);
    static void ConvertSamplingFactor(float& randomSamplingFactor);
};

#endif //visKDrawGlyphs_h