#ifndef bmgFacetStrips_h
#define bmgFacetStrips_h

//
// SECTION: System includes
//

//
//  Begin Local Includes
//
#include <utiCoordCont3D.h>
#include <odpCEnums.h>
#include <g3dColorArray.h>
#include <bmgStrips.h>

// Forward Declarations
class bmeFEMFaceList;
class bmeFEMElemList;
class bmgContourColor;
class gdrRenderer;
class odmDataSet;

class bmgFacetStrips
{
public:

    bmgFacetStrips(const bmeFEMFaceList* fList, bool checkOrient,
        bool isLayerStrip = false);

    ~bmgFacetStrips();

    void Draw(gdrRenderer& renderer,
        const utiCoordArray3D* coord,
        const utiCoordArray3D* deform,
        float dsfx,
        float dsfy,
        float dsfz,
        odpCShpRefinementLevelEnm  refinementLevel,
        bool reverseFace,
        bool shade,
        bool twoSided,
        bool cullFace,
        const g3dElemAttr* const* elemClassAttr,
        const g3dColorArray& colorArray,
        const g3dColor& currentColor,
        g3dElemAttrIndex colorTypeIndex,
        bool drawAsSingleOnly = false
    ) const;
    void DrawProbe(gdrRenderer& renderer,
        const utiCoordArray3D* coord,
        const utiCoordArray3D* deform,
        float dsfx,
        float dsfy,
        float dsfz,
        odpCShpRefinementLevelEnm  refinementLevel,
        bool reverseFace,
        bool cullFace,
        int classObjId,
        const float* const* botElev,
        const float* const* topElev,
        bool isContourPlot = false
    ) const;
    void DrawNdContour(gdrRenderer& renderer,
        const utiCoordArray3D* coord,
        const utiCoordArray3D* deform,
        float dsfx,
        float dsfy,
        float dsfz,
        odpCShpRefinementLevelEnm  refinementLevel,
        bool reverseFace,
        const odmDataSet* scalarSet,
        const bmgContourColor* contourMap,
        bool shade,
        bool twoSided,
        bool cullFace,
        bool isComplete,
        bool softTexture,
        const float* const* botElev,
        const float* const* topElev,
        bool suppressDoubleSidedShell = false
    ) const;
    void DrawQuiltContour(gdrRenderer& renderer,
        const utiCoordArray3D* coord,
        const utiCoordArray3D* deform,
        float dsfx,
        float dsfy,
        float dsfz,
        odpCShpRefinementLevelEnm  refinementLevel,
        bool reverseFace,
        const odmDataSet* scalarSet,
        const bmgContourColor* contourMap,
        bool shade,
        bool twoSided,
        bool cullFace,
        const float* const* botElev,
        const float* const* topElev,
        bool suppressDoubleSidedShell = false
    ) const;

    void DrawWithVertexNormals(gdrRenderer& renderer,
        const utiCoordArray3D* coord,
        const utiCoordArray3D* deform,
        const float* vertexNormals,
        float dsfx,
        float dsfy,
        float dsfz,
        odpCShpRefinementLevelEnm  refinementLevel,
        bool reverseFace,
        bool shade,
        bool twoSided,
        bool cullFace,
        const g3dElemAttr* const* elemClassAttr,
        const g3dColorArray& colorArray,
        const g3dColor& currentColor,
        g3dElemAttrIndex colorTypeIndex
    ) const;

    /// Draws above, below, or traversing the cut according to the cutMode enum
    /// of a cut in fill mode
    void DrawCut(gdrRenderer& renderer,
        const utiCoordArray3D* coord,
        const utiCoordArray3D* deform,
        float dsfx,
        float dsfy,
        float dsfz,
        const bmgCutField* field,
        const bmeFEMElemList* stat_set,
        float refValue,
        bool triangulate,
        odpCCutModeEnm cutMode,
        odpCShpRefinementLevelEnm  refinementLevel,
        bool reverseFace,
        bool shade,
        bool twoSided,
        bool cullFace,
        const g3dElemAttr* const* elemClassAttr,
        const g3dColorArray& colorArray,
        const g3dColor& currentColor,
        g3dElemAttrIndex colorTypeIndex
    ) const;

    /// Draws above, below, or traversing the cut according to the cutMode enum
    /// of a cut in Node Contour mode
    void DrawCutNdContour(gdrRenderer& renderer,
        const utiCoordArray3D* coord,
        const utiCoordArray3D* deform,
        float dsfx,
        float dsfy,
        float dsfz,
        const bmgCutField* field,
        const bmeFEMElemList* stat_set,
        float refValue,
        bool triangulate,
        odpCCutModeEnm cutMode,
        odpCShpRefinementLevelEnm  refinementLevel,
        bool reverseFace,
        const odmDataSet* scalarSet,
        const bmgContourColor* contourMap,
        bool shade,
        bool twoSided,
        bool cullFace,
        bool isComplete,
        bool softTexture,
        const float* const* botElev,
        const float* const* topElev,
        bool suppressDoubleSidedShell = false
    ) const;

    /// Draws above, below, or traversing the cut according to the cutMode enum
    /// of a cut in Quilt Contour mode
    void DrawCutQuiltContour(gdrRenderer& renderer,
        const utiCoordArray3D* coord,
        const utiCoordArray3D* deform,
        float dsfx,
        float dsfy,
        float dsfz,
        const bmgCutField* field,
        const bmeFEMElemList* stat_set,
        float refValue,
        bool triangulate,
        odpCCutModeEnm cutMode,
        odpCShpRefinementLevelEnm  refinementLevel,
        bool reverseFace,
        const odmDataSet* scalarSet,
        const bmgContourColor* contourMap,
        bool shade,
        bool twoSided,
        bool cullFace,
        const float* const* botElev,
        const float* const* topElev,
        bool suppressDoubleSidedShell = false
    ) const;

    /// Draws above, below, or traversing the cut according to the cutMode enum
    /// of a cut in Probe mode
    void DrawCutProbe(gdrRenderer& renderer,
        const utiCoordArray3D* coord,
        const utiCoordArray3D* deform,
        float dsfx,
        float dsfy,
        float dsfz,
        const bmgCutField* field,
        const bmeFEMElemList* stat_set,
        float refValue,
        bool triangulate,
        odpCCutModeEnm cutMode,
        odpCShpRefinementLevelEnm  refinementLevel,
        bool reverseFace,
        bool cullFace,
        int classObjId,
        const float* const* botElev,
        const float* const* topElev
    ) const;
    void BuildDiagFaceList(bmeFEMFaceList* diagList) const;
private:

    int numStrips; // 0
    bmgStrips** facetStrips; // 8, 1

    bmgFacetStrips(const bmgFacetStrips& copy);
    bmgFacetStrips& operator = (const bmgFacetStrips& assign);
};

#endif