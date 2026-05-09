/* -*- mode: c++ -*- */
#ifndef bmgDrawUtils_h
#define bmgDrawUtils_h

//
// SECTION: System includes
//

//
// Begin local includes
//
#include <bmeFEMListApp.h>
#include <sesCElemNodeRenderCTX.h>
#include <gdrRenderer.h>

//
// SECTION: Forward declarations
//
class omiBlkBitVect;

typedef g3dVector(*bmgGetFaceNormalFuncPtr)(
    const bmeMesh* meshObj,
    uint elemIndex,
    uint faceIndex,
    const void* parentPtr
    );

typedef g3dColor(*bmgGetNodeColorFuncPtr) (
    const bmeMesh* meshObj,
    uint nodeIndex,
    const g3dColor& defaultNodeColor,
    const void* parentPtr
    );

typedef g3dMarkerEnum(*bmgGetNodeMarkerTypeFuncPtr) (
    const bmeMesh* meshObj,
    uint nodeIndex,
    g3dMarkerEnum defaultNodeSymbolType,
    const void* parentPtr
    );

typedef g3dMarkerSizeEnum(*bmgGetNodeMarkerSizeFuncPtr) (
    const bmeMesh* meshObj,
    uint nodeIndex,
    g3dMarkerSizeEnum defaultNodeSymbolSize,
    const void* parentPtr
    );

typedef int(*bmgGetObjectIdFuncPtr) (
    const bmeMesh* meshObj,
    uint nodeIndex,
    const void* parentPtr
    );

//
// SECTION: Class definition
//

class bmgDrawUtils
{
public:
    bmgDrawUtils(
        int viewportId,
        gdrRenderer& _renderer,
        const bmeMesh* _meshPtr,
        const g3dPoint& _bBoxMin,
        const g3dPoint& _bBoxMax,
        bool useDL
    );
    ~bmgDrawUtils();

    ///////////////////////////////////////////////////
    // Set methods
    sesCElemNodeRenderCTX& ElemNodeRenderCTX() { return elemNodeRenderCTX; }

    // This color will be used to contrast the text/symbol color to ensure that it is visible.
    // It can be either the viewport background color in wireframe, hidden render modes
    // or the element fill color in filled or shaded mode.
    void SetColorContrastParams(bool _contrastColor,
        const g3dColor& _underlyingColor);

    void SetFaceNormalFuncPtr(bmgGetFaceNormalFuncPtr value) { faceNormalFuncPtr = value; }
    void SetNodeColorFuncPtr(bmgGetNodeColorFuncPtr value) { nodeColorFuncPtr = value; }
    void SetNodeMarkerTypeFuncPtr(bmgGetNodeMarkerTypeFuncPtr value) { nodeMarkerTypeFuncPtr = value; }
    void SetNodeMarkerSizeFuncPtr(bmgGetNodeMarkerSizeFuncPtr value) { nodeMarkerSizeFuncPtr = value; }
    void SetObjectIdFuncPtr(bmgGetObjectIdFuncPtr value) { objectIdFuncPtr = value; }

    ///////////////////////////////////////////////////
    // Get methods
    float TextScale() const { return textScale; }
    float ScaleFactor() const { return scaleFactor; }

    ///////////////////////////////////////////////////
    // Utility methods
    void DrawNodeLabelAndSymbolForPart(
        const utiCoordArray3D* coord,
        const omiBlkBitVect* displayableNodes, // Specify NULL for all nodes
        bmeFEMFaceListTrav& trav,
        bool fillIdBuffer,
        const void* parentPtr,
        const utiCoordArray3D* deformation = NULL,
        const float* dmag = NULL);

    void DrawElemLabelsForPart(
        const utiCoordArray3D* coord,
        const bmeFEMElemList* displayableElements, // Specify NULL for all classes & all elements
        bmeFEMFaceListTrav& trav,
        const void* parentPtr,
        const utiCoordArray3D* deformation = NULL,
        const float* dmag = NULL);

    void DrawFaceLabelsForPart(
        const utiCoordArray3D* coord,
        const bmeFEMElemList* displayableElements,
        bmeFEMFaceListTrav& trav,
        const void* parentPtr,
        const utiCoordArray3D* deformation = NULL,
        const float* dmag = NULL);

    static float bmgAngleTolerance1;
    static float bmgAngleTolerance2;
    static float bmgAngleTolerance3;
    static float bmgAngleTolerance4;

private:
    ////////////////////////////////////////////////////
    // Members

    // Input members
    gdrRenderer& renderer; // 0
    const bmeMesh* meshPtr; // 8, 1
    g3dPoint bBoxMin; // 16, 4
    g3dPoint bBoxMax; // 32, 8

    // Set members
    sesCElemNodeRenderCTX elemNodeRenderCTX; // 48

    // If contrastColor is true, the text/symbol color will be inverted
    // against the underlyingColor.
    bool contrastColor; // 176
    g3dColor underlyingColor; // 180, 45

    bool useDisplayList; // 196
    bmgGetFaceNormalFuncPtr faceNormalFuncPtr; // 200, 25
    bmgGetNodeColorFuncPtr nodeColorFuncPtr; // 208, 26
    bmgGetNodeMarkerTypeFuncPtr nodeMarkerTypeFuncPtr; // 216, 27
    bmgGetNodeMarkerSizeFuncPtr nodeMarkerSizeFuncPtr; // 224, 28
    bmgGetObjectIdFuncPtr objectIdFuncPtr; // 232, 29

    // Computed members
    float textScale; // 240, 60
    float rendererTextScale; // 244, 61
    float scaleFactor; // 248, 62

    ////////////////////////////////////////////////////
    // Methods
    void ComputeTextScale();

    // ComputeScaleFactor is used when 3D text is used for displaying labels
    void ComputeScaleFactor();

    void DrawLabels(
        const QString& textString,
        const int dimension,   // 2D text or 3D text
        const g3dPoint& center,
        const g3dVector& normal,
        const int offset,
        const int numGeomDim,
        bool invert = false
    );   // Which face should the label be plotted on?
    // Used when displaying labels on elements whose 
    // geometry dimension is 2

    // Hide these for now
    bmgDrawUtils(const bmgDrawUtils&);
    bmgDrawUtils& operator=(const bmgDrawUtils&);
    int operator==(const bmgDrawUtils&) const;
    int operator!=(const bmgDrawUtils&) const;
};

inline void bmgDrawUtils::SetColorContrastParams(
    bool _contrastColor,
    const g3dColor& _underlyingColor
)
{
    contrastColor = _contrastColor;
    underlyingColor = _underlyingColor;
}

#endif // #ifndef bmgDrawUtils_h