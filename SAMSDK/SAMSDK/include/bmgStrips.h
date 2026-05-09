/* -*- mode: c++ -*- */
#ifndef BMG_STRIPS_H
#define BMG_STRIPS_H

//
// SECTION: System includes
//

//
// Begin local includes
//
#include <g3dTypes.h>
#include <bmeFEMConnect.h>   // needed for ElementFaceEdge definition
#include <bmgBaseGObj.h>
#include <odpCEnums.h>
#include <g3dColorArray.h>
#include <bmgUtils.h>
#include <utiCoordCont3D.h>
//
// SECTION: Forward declarations
//
class bmeFEMList;
class bmeElementClass;
class bmgContourColor;
class bmgCutField;
class gdrRenderer;
class odmDataSet;
class bmeFEMElemList;
class shpShape;
class odmVariable;

//
// SECTION: Class definition
//

//Cut Type : through    = 0
//Cut Type : above      = 1
//Cut Type : below      = 2
//Cut Type : impossible = 3
//Cut Type : through2   = 4 - ambiguity depending on center value.

enum bmgCutType
{
    bmg_CUT_THROUGH,
    bmg_CUT_ABOVE,
    bmg_CUT_BELOW,
    bmg_CUT_IMPOSSIBLE,
    bmg_CUT_THROUGH2
};

class bmgStrips : public bmgBaseGObj
{
public:

    bmgStrips();
    bmgStrips(g3dPrimitiveEnum type,
        const bmeFEMList* FEMList,
        const bmeElementClass* cls);

    virtual ~bmgStrips();
    const int* LenStrips() const { return lenStrips; }
    int NumStrips() const { return numStrips; }
    int NumSingleEntities() const { return numSingleEntities; }
    const ElementFaceEdge* SingleEntities() const { return &(strips[allocSize - numSingleEntities]); }
    const ElementFaceEdge* Strips() const { return strips; }
    void Reset();
    g3dPrimitiveEnum StripType() const { return stripType; }
    const bmeElementClass* GetElemClass() const { return elemClass; }

    // Build
    virtual void BuildStrip(bool checkOrient, bool isLayerStrip = false) = 0;
    // Draw methods
    virtual void Draw(gdrRenderer& renderer,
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
    virtual void DrawProbe(gdrRenderer& renderer,
        const utiCoordArray3D* coord,
        const utiCoordArray3D* deform,
        float dsfx,
        float dsfy,
        float dsfz,
        odpCShpRefinementLevelEnm  refinementLevel,
        bool reverseFace,
        bool cullFace,
        int partMapId,
        const float* botElev,
        const float* topElev,
        bool isContourPlot = false
    ) const;
    virtual void DrawNdContour(gdrRenderer& renderer,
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
        const float* botElev,
        const float* topElev,
        bool suppressDoubleSidedShell = false
    ) const;
    virtual void DrawQuiltContour(gdrRenderer& renderer,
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
        const float* botElev,
        const float* topElev,
        bool suppressDoubleSidedShell = false
    ) const;

    virtual void DrawWithVertexNormals(gdrRenderer& renderer,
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

    /// Draws above, below, or traversing based on cutMode enum
    /// of a cut
    virtual void DrawCut(gdrRenderer& renderer,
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

    /// Draws above, below, or traversing based on cutMode enum
    /// of a cut in Node contour mode
    virtual void DrawCutNdContour(gdrRenderer& renderer,
        const utiCoordArray3D* coord,
        const utiCoordArray3D* deform,
        float dsfx,
        float dsfy,
        float dsfz,
        const bmgCutField* field,
        const bmeFEMElemList* stat_set,
        float refValue,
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
        const float* botElev,
        const float* topElev,
        bool suppressDoubleSidedShell = false
    ) const;

    /// Draws above, below, or traversing based on cutMode enum
    /// of a cut in Quilt contour mode
    virtual void DrawCutQuiltContour(gdrRenderer& renderer,
        const utiCoordArray3D* coord,
        const utiCoordArray3D* deform,
        float dsfx,
        float dsfy,
        float dsfz,
        const bmgCutField* field,
        const bmeFEMElemList* stat_set,
        float refValue,
        odpCCutModeEnm cutMode,
        odpCShpRefinementLevelEnm  refinementLevel,
        bool reverseFace,
        const odmDataSet* scalarSet,
        const bmgContourColor* contourMap,
        bool shade,
        bool twoSided,
        bool cullFace,
        const float* botElev,
        const float* topElev,
        bool suppressDoubleSidedShell = false
    ) const;

    /// Draws above, below, or traversing based on cutMode enum
    /// of a cut in Probe mode
    virtual void DrawCutProbe(gdrRenderer& renderer,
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
        int partMapId,
        const float* botElev,
        const float* topElev
    ) const;
    void BuildDiagFaceList(bmeFEMFaceList* diagList) const;
protected:

    int CountFaceConnectedFaces(ElementFaceEdge curFace,
        const bmeFEMConnect* connObj,
        uchar* used,
        int* count,
        ElementFaceEdge* conn_edges,
        const bmeElementClass** conn_cls,
        bool allEdges,
        bool checkOrientation
    );
    int CountQuadOpposedFaces(ElementFaceEdge curFace,
        const bmeFEMConnect* connObj,
        uchar* used,
        ElementFaceEdge* conn_edges,
        const bmeElementClass** conn_cls,
        bool& triangle
    );

    int UsedFacesByClass(uchar* used,
        ElementFaceEdge* curFace
    );

    virtual void Draw1OrderStrips(
        gdrRenderer& renderer,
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
        bool isCut
    ) const = 0;
    virtual void Draw1OrderSingles(
        gdrRenderer& renderer,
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
        int nStrips,
        int numSingles
    ) const = 0;
    virtual void Draw2OrderStrips(
        gdrRenderer& renderer,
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
        bool isCut
    ) const = 0;
    virtual void Draw2OrderSingles(
        gdrRenderer& renderer,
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
        int nStrips,
        int numSingles
    ) const = 0;
    virtual void DrawHOrderSingles(
        gdrRenderer& renderer,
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
        int numPoints[6],
        int numFacets[6],
        float* coeff[6],
        int* HOConnect[6],
        int nStrips,
        int numSingles
    ) const;

    virtual void Draw1OStripsNdContour(gdrRenderer& renderer,
        const utiCoordArray3D* coord,
        const utiCoordArray3D* deform,
        float dsfx,
        float dsfy,
        float dsfz,
        odpCShpRefinementLevelEnm  refLevel,
        bool reverseFace,
        const odmDataSet* scalarSet,
        const bmgContourColor* contourMap,
        bool shade,
        bool twoSided,
        bool cullFace,
        bool isComplete,
        bool isCut,
        const float* botElev,
        const float* topElev,
        bool suppressDoubleSidedShell) const;
    virtual void Draw1OSinglesNdContour(gdrRenderer& renderer,
        const utiCoordArray3D* coord,
        const utiCoordArray3D* deform,
        float dsfx,
        float dsfy,
        float dsfz,
        odpCShpRefinementLevelEnm  refLevel,
        bool reverseFace,
        const odmDataSet* scalarSet,
        const bmgContourColor* contourMap,
        bool shade,
        bool twoSided,
        bool cullFace,
        bool isComplete,
        bool softTexture,
        int nStrips,
        int numSingles,
        const float* botElev,
        const float* topElev,
        bool suppressDoubleSidedShell) const;
    virtual void Draw2OStripsNdContour(gdrRenderer& renderer,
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
        bool isCut,
        const float* botElev,
        const float* topElev,
        bool suppressDoubleSidedShell) const;
    virtual void Draw2OSinglesNdContour(gdrRenderer& renderer,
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
        int nStrips,
        int numSingles,
        const float* botElev,
        const float* topElev,
        bool suppressDoubleSidedShell) const;
    virtual void DrawHOSinglesNdContour(gdrRenderer& renderer,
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
        int numPoints[6],
        int numFacets[6],
        float* coeff[6],
        int* HOConnect[6],
        int nStrips,
        int numSingles,
        const float* botElev,
        const float* topElev) const;

    virtual void Draw1OStripsQuiltContour(gdrRenderer& renderer,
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
        bool isCut,
        const float* botElev,
        const float* topElev,
        bool suppressDoubleSidedShell) const;
    virtual void Draw1OSinglesQuiltContour(gdrRenderer& renderer,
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
        int nStrips,
        int numSingles,
        const float* botElev,
        const float* topElev,
        bool suppressDoubleSidedShell) const;
    virtual void Draw2OStripsQuiltContour(gdrRenderer& renderer,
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
        bool isCut,
        const float* botElev,
        const float* topElev,
        bool suppressDoubleSidedShell) const;
    virtual void Draw2OSinglesQuiltContour(gdrRenderer& renderer,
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
        int nStrips,
        int numSingles,
        const float* botElev,
        const float* topElev,
        bool suppressDoubleSidedShell) const;
    virtual void DrawHOSinglesQuiltContour(gdrRenderer& renderer,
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
        int numPoints[6],
        int numFacets[6],
        float* coeff[6],
        int* HOConnect[6],
        int nStrips,
        int numSingles,
        const float* botElev,
        const float* topElev) const;

    virtual void Draw1OStripsProbe(gdrRenderer& renderer,
        const utiCoordArray3D* coord,
        const utiCoordArray3D* deform,
        float dsfx,
        float dsfy,
        float dsfz,
        odpCShpRefinementLevelEnm  refinementLevel,
        bool reverseFace,
        bool cullFace,
        int partMapId,
        bool isCut,
        const float* botElev,
        const float* topElev) const;
    virtual void Draw1OSinglesProbe(gdrRenderer& renderer,
        const utiCoordArray3D* coord,
        const utiCoordArray3D* deform,
        float dsfx,
        float dsfy,
        float dsfz,
        odpCShpRefinementLevelEnm  refinementLevel,
        bool reverseFace,
        bool cullFace,
        int partMapId,
        int nStrips,
        int numSingles,
        const float* botElev,
        const float* topElev) const;
    virtual void Draw2OStripsProbe(gdrRenderer& renderer,
        const utiCoordArray3D* coord,
        const utiCoordArray3D* deform,
        float dsfx,
        float dsfy,
        float dsfz,
        odpCShpRefinementLevelEnm  refinementLevel,
        bool reverseFace,
        bool cullFace,
        int partMapId,
        bool isCut,
        const float* botElev,
        const float* topElev) const;
    virtual void Draw2OSinglesProbe(gdrRenderer& renderer,
        const utiCoordArray3D* coord,
        const utiCoordArray3D* deform,
        float dsfx,
        float dsfy,
        float dsfz,
        odpCShpRefinementLevelEnm  refinementLevel,
        bool reverseFace,
        bool cullFace,
        int partMapId,
        int nStrips,
        int numSingles,
        const float* botElev,
        const float* topElev) const;
    virtual void DrawHOSinglesProbe(gdrRenderer& renderer,
        const utiCoordArray3D* coord,
        const utiCoordArray3D* deform,
        float dsfx,
        float dsfy,
        float dsfz,
        odpCShpRefinementLevelEnm  refinementLevel,
        bool reverseFace,
        bool cullFace,
        int partMapId,
        int numPoints[6],
        int numFacets[6],
        float* coeff[6],
        int* HOConnect[6],
        int nStrips,
        int numSingles,
        const float* botElev,
        const float* topElev) const;

    virtual void Draw1OrderWithVertexNormals(gdrRenderer& renderer,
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

    /// Draws above, below, or traversing based on cutMode enum
    /// of a cut for first order faces or lines not included in strips - 
    /// empty base class method
    virtual void DrawCut1OSingles(gdrRenderer& renderer,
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
        g3dElemAttrIndex colorTypeIndex,
        int nStrips,
        int numSingles
    ) const;

    /// Draws above, below, or traversing based on cutMode enum
    /// of a cut for second order faces or lines not included in strips - 
    /// empty base class method
    virtual void DrawCut2OSingles(gdrRenderer& renderer,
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
        g3dElemAttrIndex colorTypeIndex,
        int nStrips,
        int numSingles
    ) const;


    /// Draws above, below, or traversing based on cutMode enum
    /// of a cut for first order faces or lines not included in strips 
    /// in Node Contour mode - empty base class method
    virtual void DrawCut1OSinglesNdContour(gdrRenderer& renderer,
        const utiCoordArray3D* coord,
        const utiCoordArray3D* deform,
        float dsfx,
        float dsfy,
        float dsfz,
        const bmgCutField* field,
        const bmeFEMElemList* stat_set,
        float refValue,
        odpCCutModeEnm cutMode,
        odpCShpRefinementLevelEnm  refLevel,
        bool reverseFace,
        const odmDataSet* scalarSet,
        const bmgContourColor* contourMap,
        bool shade,
        bool twoSided,
        bool cullFace,
        bool isComplete,
        bool softTexture,
        int nStrips,
        int numSingles,
        const float* botElev,
        const float* topElev,
        bool suppressDoubleSidedShell) const;

    /// Draws above, below, or traversing based on cutMode enum
    /// of a cut for second order faces or lines not included in strips 
    /// in Node Contour mode - empty base class method
    virtual void DrawCut2OSinglesNdContour(gdrRenderer& renderer,
        const utiCoordArray3D* coord,
        const utiCoordArray3D* deform,
        float dsfx,
        float dsfy,
        float dsfz,
        const bmgCutField* field,
        const bmeFEMElemList* stat_set,
        float refValue,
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
        int nStrips,
        int numSingles,
        const float* botElev,
        const float* topElev,
        bool suppressDoubleSidedShell) const;

    /// Draws above, below, or traversing based on cutMode enum
    /// of a cut for first order faces or lines not included in strips 
    /// in Quilt Contour mode - empty base class method
    virtual void DrawCut1OSinglesQuiltContour(gdrRenderer& renderer,
        const utiCoordArray3D* coord,
        const utiCoordArray3D* deform,
        float dsfx,
        float dsfy,
        float dsfz,
        const bmgCutField* field,
        const bmeFEMElemList* stat_set,
        float refValue,
        odpCCutModeEnm cutMode,
        odpCShpRefinementLevelEnm  refinementLevel,
        bool reverseFace,
        const odmDataSet* scalarSet,
        const bmgContourColor* contourMap,
        bool shade,
        bool twoSided,
        bool cullFace,
        int nStrips,
        int numSingles,
        const float* botElev,
        const float* topElev,
        bool suppressDoubleSidedShell) const;

    /// Draws above, below, or traversing based on cutMode enum
    /// of a cut for second order faces or lines not included in strips 
    /// in Quilt Contour mode - empty base class method
    virtual void DrawCut2OSinglesQuiltContour(gdrRenderer& renderer,
        const utiCoordArray3D* coord,
        const utiCoordArray3D* deform,
        float dsfx,
        float dsfy,
        float dsfz,
        const bmgCutField* field,
        const bmeFEMElemList* stat_set,
        float refValue,
        odpCCutModeEnm cutMode,
        odpCShpRefinementLevelEnm  refinementLevel,
        bool reverseFace,
        const odmDataSet* scalarSet,
        const bmgContourColor* contourMap,
        bool shade,
        bool twoSided,
        bool cullFace,
        int nStrips,
        int numSingles,
        const float* botElev,
        const float* topElev,
        bool suppressDoubleSidedShell) const;

    /// Draws above, below, or traversing based on cutMode enum
    /// of a cut for first order faces or lines not included in strips 
    /// in probe mode - empty base class method
    virtual void DrawCut1OSinglesProbe(
        gdrRenderer& renderer,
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
        int partMapId,
        int nStrips,
        int numSingles,
        const float* botElev,
        const float* topElev) const;

    /// Draws above, below, or traversing based on cutMode enum
    /// of a cut for second order faces or lines not included in strips 
    /// in probe mode - empty base class method
    virtual void DrawCut2OSinglesProbe(
        gdrRenderer& renderer,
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
        int partMapId,
        int nStrips,
        int numSingles,
        const float* botElev,
        const float* topElev
    ) const;

    /// For all strips checks if they are cut by the reference value and sets
    /// the bmg_CutStrip & bmg_CutInStrips flags accordingly
    void CheckCutStrips(const bmgCutField* field,
        const bmeFEMElemList* stat_set,
        float refValue,
        odpCCutModeEnm cutMode,
        bool softTexture
    ) const;

    /// method to compact memory after strip set-up
    void Compact();

    /// static values for checking if a strip is cut
    static const unsigned int  bmg_StripMask[];

    /// static Buffer for checking if a strip is cut
    static unsigned int* bmg_CutStrip;

    /// allocated size of static Buffer bmg_CutStrip 
    static unsigned int bmg_CutStripSize;

    /// static Buffer for checking if strip entities are cut
    static unsigned int* bmg_CutInStrips;

    /// allocated size of static Buffer bmg_CutInStrips 
    static unsigned int bmg_CutInStripsSize;

    /// static values giving the cut type for triangular faces
    static const unsigned char bmg_TriangleCutType[];

    /// static values giving the cut nodes of the face above the cut
    static const short bmg_TriangleAboveNodes[];

    /// static values giving the number of nodes of the face above the cut
    static const unsigned short bmg_TriangleAboveNumNodes[];

    /// static values giving the cut nodes of the face below the cut
    static const short bmg_TriangleBelowNodes[];

    /// static values giving the number of nodes of the face below the cut
    static const unsigned short bmg_TriangleBelowNumNodes[];

    /// static values giving the type of cut for quads
    static const unsigned char bmg_QuadCutType[];

    /// static values giving the cut nodes of the quad above the cut
    static const short bmg_QuadAboveNodes[];

    /// static values giving the number of nodes of the quad above the cut
    static const unsigned short bmg_QuadAboveNumNodes[];

    /// static values giving the cut nodes of the quad below the cut
    static const short bmg_QuadBelowNodes[];

    /// static values giving the number of nodes of the quad below the cut
    static const unsigned short bmg_QuadBelowNumNodes[];

    /// static values giving the type of cut for lines
    static const unsigned char bmg_LineCutType[];

    /// static values giving the number of nodes of the line above the cut
    static const unsigned char bmg_LineAboveNodes[];

    /// static values giving the number of nodes of the line below the cut
    static const unsigned char bmg_LineBelowNodes[];

    /// static values giving the number of nodes of the line cut
    static const unsigned char bmg_LineNumNodes[];
    static const unsigned char bmg_EdgeToDiag[4][2];

protected:
    g3dPrimitiveEnum stripType; // 8, 2 g3dLines, g3dTris, g3dQuads
    int allocSize; // 12, 3
    int numStrips; // 16, 4
    int numStripEntities; // 20, 5
    int numSingleEntities; // 24, 6
    int lenSize; // 28, 7
    int* lenStrips; // 32, 4
    ElementFaceEdge* strips; // 40, 5 need the element for contour/color etc.
    // The edge should give the last edge and 
    // last node of the face or line
    const bmeFEMList* list; // 48, 6
    const bmeElementClass* elemClass; // 56, 7
};

#endif  // #ifndef BMG_STRIPS_H
