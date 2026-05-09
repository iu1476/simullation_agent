/* -*- mode: c++ -*- */
#ifndef bmgUtils_h
#define bmgUtils_h

// Begin local includes

#include <bmeFEMConnect.h>
#include <cowListInt.h>
#include <g3dVector.h>
#include <g3dColor.h>
#include <omuVarrayPtr.h>
#include <bmeTypes.h>
#include <bmeMesh.h>
#include <odpCEnums.h>
#include <gdyCompositeHit.h>
#include <utiCoordCont3D.h>
#include <cowMapInt2ListInt.h>
#include <sesCCanvasEnums.h>
#include <QVector>
// End local includes

//
// Forward declarations
//
class g3dPoint;
class shpShape;
class bmeFEMElemList;
class bmeFEMEdgeList;
class bmeFEMFaceList;
class bmeFEMListSet;
class bmgHitRecord;
class bmeMesh;
class bmgFaceList;
class gdyCompositeHitSet;
class gdyBitVecCompHit;
class gdySingleCompHit;
class g3dXForm;
class bmgShpUserOptions;
class gslPoint;
class gslVector;
class gdrRenderer;
class dtuDatumCsys;

typedef float odmVector[3];
static const float visKLengthTolerance = 1.0e-05f;

//
// Class definition
//


void bmg_getAdjacentElementsByAngle(const bmeMesh* mesh, int elementId, double feature_angle, QVector<int> elementIndices);
void bmg_getElementNormal(const int numNodesPerElem, const bmeNodeData nodeData, const int* connectivity, float& x, float& y, float& z);

float bmg_ship_getVectorAngle(float* vector1, float* vector2);
void bmg_ship_getElementNormal(const bmeMesh* mesh, int elIndex, float* normal);
void bmg_ship_getAdjacentElementsByAngle(const bmeMesh* mesh, int elIndex, QVector<int>& indices, float angle = 20.0);
void bmg_getAdjacentElementsByAngle(const bmeMesh* mesh, int elIndex, QVector<int>& indices, float angle = 20.0);

QVector<int> bmg_ship_getAdjacentElementsByAngleWithNoRecur(const bmeMesh* mesh, int elIndex, float angle = 20.0, const QVector<int>& indices = QVector<int>());
QVector<int> bmg_getAdjacentElementsByAngleWithNoRecur(const bmeMesh* mesh, int elIndex, float angle, const QVector<int>& indices);

void bmgExtractSurfaceFromMesh(
    const bmeFEMElemList& elemList,
    bmeFEMFaceList& faces
);

// nmr hit records returned
int bmgPropagateHitsByAngle(
    const bmeMesh* mesh,            // mesh
    const bmeFEMFaceList& externfaces, //(faces only)
    const bmeFEMElemList* active_elems, //active elements (NULL if all)
    double feature_angle,              // 0..90 degrees
    const gdySingleCompHit& seed_pick, //seed face
    gdyCompHitType picktype,           //actual entity type to pick
    const utiCoordArray3D* nodeCoords,
    float dMag[3],
    const utiCoordArray3D* deformations,
    bmeFEMFaceList& picklis,
    bool ignore
);

int bmgPropagateHitsByAngle(
    const bmeMesh* mesh,            // mesh
    const bmeFEMFaceList& externfaces, //(faces only)
    const bmeFEMFaceList* active_elems, //active elements (NULL if all)
    double feature_angle,              // 0..90 degrees
    const gdySingleCompHit& seed_pick, //seed face
    gdyCompHitType picktype,           //actual entity type to pick
    const utiCoordArray3D* nodeCoords,
    float dMag[3],
    const utiCoordArray3D* deformations,
    gdyCompositeHitSet& expanded_pick,
    bool tf1,
    bool ignore
);

void bmgAmbiguousHitsByAngle(
    const bmeMesh* mesh,            // mesh
    const bmeFEMFaceList& externfaces, //(faces only)
    double feature_angle,              // 0..90 degrees
    bool internal_flag,
    bool external_flag,
    const gdyCompositeHit& input_pick,
    const utiCoordArray3D* nodeCoords,
    float dMag[3],
    const utiCoordArray3D* deformations,
    gdyCompositeHitSet& expanded_pick
);

/*todo
int
bmg_ExpandSetPick(
    const gdy_CompositeHit& pick,
    const bmeMesh* mesh,
    const bmeFEMElemList& elemList,
    gdy_CompositeHitSet& expanded_picks);
    */
bmgHitRecord bmgGetMeshHitRecord(bmeCType ct, uint jnum, const bmeMesh*, uint pnum);

bmgHitRecord bmgGetMeshSurfHitRecord(uint jnum, const bmeMesh*, uint pnum);

// return true if the FEMListSet was modified
bool bmgFEMListSetFromComposite(
    bmeFEMListSet& set,
    const gdyCompositeHit& comphit,
    bool add
);

void bmgCsysBitsFromComposite(
    bmeFEMListSet& set,
    const gdyCompositeHit& comphit,
    bool add
);

bmeCType bmgCTypeFromCompType(gdyCompHitType hittype);

gdyCompHitType bmgCompTypeFromCType(bmeCType ctype);

/*todo
void
bmg_HitRecordToGdyCompHitCTX(const bmgHitRecord&, gdyCompositeHitCTX&);
*/
g3dVector bmgGetFaceNormal(const bmeMesh* mesh,
    uint elemIndex, uint elemFaceIndex);
/*
void
bmg_setSilhouetteEdges(
    const bmg_FaceList& extFaceList,
    const bmeFEMFaceList& flist,
    const g3dPoint& ptCameraPos,
    g3d_Vector& vViewDir,
    bmeFEMEdgeList& silhouettelist,
    const utiCoordArray3D* coords);

void
bmg_GetAdjacentFaces(const bmeFEMFaceList& faceList,
    bmeFEMFaceList& newFaceList);


*/
void bmgIsInterior(
    const bmeMesh* mesh,
    const gdyCompositeHit* hit,
    omiBlkBitVect& internalBitVec
);

/*todo

bool bmg_BelongsToSolid(const bmeMesh* mesh, const gdyCompositeHitCTX& ctx, int index);
// so that surface has faces from one side only
void
bmg_FixInternalSurfaces(
    int instId,
    const bmeMesh* mesh,
    const gdy_CompositeHitSet* hitset,
    gdy_CompositeHitSet* new_hitset);

cowListInt
bmg_GetInstanceIds(const gdy_CompositeHitSet* hitset);
*/
float* bmgQuadraticLineRefinement(
    odpCShpRefinementLevelEnm refinementLevel,
    int& numSegments
);
/*
void
bmg_GetQuadraticFacets
(
    odpC_ShpRefinementLevelEnm  refinementLevel,
    const shpShape* shp,
    float* coeff[],
    int* HOConnect[],
    int* numPoints,
    int* numFacets
);

float*
bmg_QuadraticQuadRefinement
(
    odpC_ShpRefinementLevelEnm  refinementLevel,
    int  numNodes,
    int  numNodePerXEdge,
    int& numPoints,
    int& numFacets,
    int** HOConnect
);

float*
bmg_QuadraticTriRefinement
(
    odpC_ShpRefinementLevelEnm  refinementLevel,
    int& numPoints,
    int& numTris,
    int** HOConnect
);

int
bmg_SegmentsByRefinement
(
    odpC_ShpRefinementLevelEnm refinementLevel
);

*/

bool bmgGetNormalizedFaceVector(
    const shpShape* elemShape,
    unsigned int faceIdx,
    const int* elemConn,
    const utiCoordArray3D* nodeCoords,
    float dMag[3],
    const utiCoordArray3D* deformations,
    g3dVector& normal
);

void bmgComputeFeatureEdges(
    const bmeFEMFaceList& faceList,
    float featAngle,
    const utiCoordArray3D* nodeCoords,
    float dMag[3],
    const utiCoordArray3D* deformations,
    bmeFEMEdgeList& edgeList
);

void bmgComputeFreeEdges(const bmeFEMElemList& elemList, bmeFEMEdgeList& edgeList);
void bmgComputeUniqueElemEdges(const bmeFEMElemList& elemList, bmeFEMEdgeList& edgeList);
void bmgComputeUniqueFaceEdges(const bmeFEMFaceList& faceList, bmeFEMEdgeList& edgeList);
void bmgComputeExtrudeXForm(
    const g3dXForm& baseXForm,
    float extrudeDepth,
    g3dXForm& extrudeXForm
);
/*
void
bmg_ComputeSweepXForm(const g3dXForm& baseXForm,
    float startAngle,
    float sweepAngle,
    int numSegments,
    int segment,
    g3dXForm& sweepXForm);
bool bmg_LEndian();
int bmg_SwitchEndian(int id);
*/

enum AxisEnm { X_AXIS, Y_AXIS, Z_AXIS };

void bmgLocalGetFaceNormal(int, int, const bmeMesh*, gdySurfType, g3dPoint&, g3dVector&);
void bmgLocalGetEdgeNormal(int, int, int, double, bool, bool, const bmeMesh*, g3dPoint&, g3dVector&);

void bmgLocalGetPoint(int, const bmeMesh*, g3dPoint&, g3dVector&, bool);
/*
void
bmg_DrawArrowHead(gdr_Renderer& renderer,
    float             length,
    const g3dXForm& xForm,
    AxisEnm           axis,
    bool              reverseArrow,
    odpC_ArrowHeadEnm arrowHeadStyle,
    float             tipSize,
    bool              repeat = false);

void
bmg_DrawArrowLabel(gdr_Renderer& renderer,
    const g3dPoint& p,
    const g3d_Vector& v,
    float label,
    const cow_String& textColor,
    const cow_String& textFont,
    int numDigits,
    sesC_LegendNumberFormatEnm numberFormat,
    bool ignoreDepth,
    bool reverse = false);

void
bmg_ComputeFormattedString(float value,
    int numDigits,
    sesC_LegendNumberFormatEnm numberFormat,
    cow_String& output,
    float tolerance = -1.0);

void
bmg_DetermineUserSystem(int componentType,
    const dtuDatumCsys& csys,
    const g3dPoint& coord,
    const odmVector& vector,
    g3d_Vector& v,
    float& selectedComponent,
    bool isLocationDependent,
    float& vectorMax, float& vectorMin);

float
bmg_TriangleArea(const gslPoint& A,
    const gslPoint& B,
    const gslPoint& C,
    gsl_Vector& normal,
    float& x_centroid,
    float& y_centroid,
    float& z_centroid);
    */
int bmgConvertCompHitSetToBmgHits(const gdyCompositeHitSet* comp_set, omuVarrayPtr& bmgs);
/*
bool bmg_CylinderContainsPoint(const g3d_Vector& cylCenter1,
    const g3d_Vector& cylCenter2,
    const float cylRadius,
    const g3d_Vector& pnt);
*/

////
// bmg_ExpandAlongFeatureEdges (currently only supports nodes and elements)
////
// orderedIndices is valid only when a valid endIndex is passed in
bool bmgExpandAlongFeatureEdges(
    double angle,
    const bmeFEMEdgeList& featEdges,
    const gdyCompositeHitCTX& ctx,
    const bmeMesh* mesh,
    const utiCoordArray3D* nodeCoords,
    float dMag[3],
    const utiCoordArray3D* deformations,
    const bmeFEMElemList* displayedElems,
    int endIndex,
    bmeFEMEdgeList& eList,
    gdyCompositeHitSet& retSet,
    cowListInt* orderedIndices = NULL
);

bool bmgFindEdgeNormals(
    const bmeMesh* mesh,
    uint elemIdx,
    uint faceIdx,
    uint edgeIdx,
    const bmeElementClass& elemCls,
    const int* elemConn,
    const utiCoordArray3D* nodeCoords,
    float dMag[3],
    float* normal,
    float& normMag,
    bool is3D,
    float* tang,
    float& tangMag,
    uint&,
    const uint*
);

void bmgRemoveSharpEdgedBoundaryElementFaces(bmeFEMFaceList& list);

#endif