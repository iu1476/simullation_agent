/* -*- mode: c++ -*- */
#ifndef prtFUtils_h
#define prtFUtils_h

//
// Includes
//

// Begin local includes
#include <cowListDouble.h>
#include <ftrPrimaryObject.h>
#include <gmlListComponent.h>
#include <gslDot.h>
#include <gslStLine.h>
#include <gslPoint.h>
#include <gmlInstanceGC.h>
#include <omiBlkBitVect.h>
#include <omiIntTablePtr.h>
#include <omuVarrayInt.h>
#include <prtFSymConst.h>

class ftrEvaluatedDatum;
class ftrEvaluatedRep;
class ftrFeature;
class ftrFeatureList;
class brpHitRecord;
class gmlCoedgeGI;
class gmlFaceGI;
class gmlVertexGI;
class gmlInstanceGC;
class prtFElementFaceInfo;
class prtFAttPtsOnEdgeData;
class rgnKRegion;

typedef bool (*prtFComputeRayIntersectionsCB)(const ftrFeatureList* featList,
    const gslArrayPoint& points,
    const omuVarrayInt& iPtLabels,
    const gslArrayVector& dirs,
    const gmlListInstanceGC& gcs,
    const omiIntTablePtr& mesh_face_lists,
    omuVarrayPtr& output_pts,
    prtFProjectionLayers iLayerEnm,
    int iNumLayers,
    double iDistLayers);

typedef bool (*prtFComputeClosestPointsCB)(const ftrFeatureList* featList,
    const gslArrayPoint& points,
    const omuVarrayInt& iPtLabels,
    const gmlListInstanceGC& gcs,
    const omiIntTablePtr& mesh_face_lists,
    omuVarrayPtr& output_ptr);

void prtFRegisterComputeRayIntersectionsCB(prtFComputeRayIntersectionsCB in);

void prtFRegisterClosestPointsCB(prtFComputeClosestPointsCB in);

bool
prtFGetProjectedPoints(const ftrFeatureList* featList,
    gslArrayPoint iSrcPts,
    prtFProjectionMethod iProjectionMethod,
    gmlListInstanceGC iGeomFaces,
    omuVarrayInt& iElemFaceIds,
    omuVarrayPtr& oTgtPts,
    gslStLine* ipDirection = NULL,
    prtFProjectionLayers iLayerEnm = prtF_LAYERS_ONE,
    int iNumLayers = 0,
    double iDistLayers = 0.0);

bool
prtFGetProjectedPointsByProximity(const ftrFeatureList* iFList,
    gslArrayPoint iSrcPts,
    omuVarrayInt& iPtLabels,
    gmlListInstanceGC iGeomFaces,
    omiIntTablePtr& iElemFacesTable,
    omuVarrayPtr& oTgtPts);

//please note that there is an assumption here that the spacing should be
//less than the distance. If the spacing is exactly same as the distance,
//then turn on the create end point option
bool
prtFCreatePtsBySpacing(gslDot* ipStartPt, gslDot* ipEndPt, double iSpacing,
    gslArrayPoint& oPoints,
    bool iIncludePtAtStartPt = true,
    bool iIncludePtAtEndPt = true);

bool
prtFCreatePtsByNumber(gslDot* ipStartPt,
    gslDot* ipEndPt, int iNumPts,
    gslArrayPoint& oPoints,
    bool iIncludePtAtStartPt = true,
    bool iIncludePtAtEndPt = true);

bool
prtFCreatePtsAlongDirection(gslDot* ipStartPt,
    gslStLine* ipDirection,
    double iSpacing, int iNumPts,
    gslArrayPoint& oPoints,
    bool iIncludePtAtStartPt = true);

bool
prtFCreatePtsAlongDirection(gslDot* ipStartPt,
    gslDot* ipEndPt,
    double iSpacing, int iNumPts,
    gslArrayPoint& oPoints,
    bool iIncludePtAtStartPt = true);

void
prtFGetMeshFaceTable(const ftrFeatureList* featList,
    omuVarrayInt& iElemFaceIds,
    omiIntTablePtr& oMeshFacesTable);

bool
prtFEvaluateSrcToTgtDir(const ftrFeatureList* ipFlist,
    omuVarrayPtr& iSrcPts,
    gmlListInstanceGC& iTgtGeomFaces,
    omuVarrayInt& iTgtElemFaceIds,
    gslStLine*& opSrcToTgtProjDir);

bool
prtFGetFaceNormalAtPoint(const ftrFeatureList* ipFlist,
    const gslPoint& iPt, const gmlInstanceGC& iGC,
    const prtFElementFaceInfo* ipElemFaceInfo,
    gslVector& oFaceNormal);

bool
prtFAlignDirWithDirFromPoint(const ftrFeatureList* ipFlist,
    const gslDot* ipDot,
    gslStLine& ioStLine);

double
prtFGetEdgeLength(const gmlListComponent& iCoedges);

bool
prtFCreatePtsAlongEdgesByNumber(const gmlListComponent& iCoedges,
    int iStartVtxId,
    double iOffsetFromStartPt,
    double iOffsetFromEndPt,
    int iNumPts,
    gslArrayPoint& oPoints,
    omuVarrayPtr& oDetailedPtData, //list of prtFAttPtsOnEdgeData
    bool iClosedLoop = false,
    bool iClosedLoopSingleVtxFlipSense = false);

bool
prtFCreatePtsAlongEdgesBySpacing(const gmlListComponent& iCoedges,
    int iStartVtxId,
    double iSpacing, double iOffsetFromStartPt,
    gslArrayPoint& oPoints,
    omuVarrayPtr& oDetailedPtData, //list of prtFAttPtsOnEdgeData
    int iMaxNumPoints = -1,
    bool iClosedLoopSingleVtxFlipSense = false);
//iMaxNumPoints < 0 default of less than zero, if you don't want any limitation

bool
prtFCreatePointPatternAlongDirection(omuVarrayPtr& iDetailedPtData,
    const gslPoint& iStartPt,
    const gslPoint& iEndPt,
    //const gslDot* ipStartPt,
    //const gslDot* ipEndPt,
    int iNumRows, double iOffset,
    double iSpacing,
    gslArrayPoint& oPoints);

bool
prtFCreatePointPatternOrthogonally(const ftrFeatureList* ipFlist,
    omuVarrayPtr& iOrderedCoedgeList,
    const gmlFaceGI* ipRefFace,
    int iNumRows, double iOffset,
    double iSpacing,
    gslArrayPoint& oPoints);

bool
prtFGetFacesConnectedToEdgesAndFace(omuVarrayPtr& iOrderedCoedgeList,
    const gmlFaceGI* ipRefFace);

bool
prtFUpdateFaceData(prtFAttPtsOnEdgeData* pTgtData,
    const prtFAttPtsOnEdgeData* pSrcData);

bool
prtFGetPointsOnFaces(const ftrFeatureList* ipFlist,
    prtFAttPtsOnEdgeData* ipEdgeData,
    int iCoedgeIndex,
    omuVarrayPtr& iOrderedCoedgeList,
    int iNumRows, double iOffset,
    double iSpacing,
    gslArrayPoint& oPoints);

bool
prtFIsPtInsideSpline(const gmlCoedgeGI* ipCoedge,
    bool iStartToEnd,
    double iValidParam,
    double iNewParam,
    double iArcLen,
    double iNormDistError,
    double iStartParam, double iEndParam);

bool
prtFSplineDistCheck(double iADist,
    double iODist,
    double iNormDistError);

bool
prtFGetAdjacentFaceFromFaces(const gmlFaceGI* ipFace,
    const gmlListComponent& iFaces,
    omiBlkBitVect& iExcludeFaces, //the faces in this list should not be used
    omiBlkBitVect& iLocalFaces, //these faces have been visited already
    const gmlFaceGI*& opFace);

bool
prtFManageExternalAttachmentSet(ftrFeatureList* ipFlist,
    int iAttFtrId,
    bool iCreateSet,
    QString& iSetName);

bool
prtFGetAttachmentFtrEnts(ftrFeatureList* fl,
    int iAttFtrId,
    omuVarrayPtr& oVtxArray,
    omuVarrayPtr& oEdgeArray);

class prtFElementFaceInfo
{
public:
    uint instId;
    uint combi_faceId;
};

class prtFPointProjectResults
{
public:
    ~prtFPointProjectResults();

    gslPoint sourcePoint;
    int m_PtLabel;
    gslArrayPoint targetPoints;
    gmlListInstanceGC targetGCs;
    omuVarrayPtr targetElementFaces;//list of prtFElementFaceInfo
};

class prtFAttLinesConnectivityData
{
public:
    ~prtFAttLinesConnectivityData();

    gslPoint m_SrcPt;
    gmlInstanceGC m_SrcFace;
    omuVarrayPtr m_SrcElemFace;

    gslArrayPoint m_TgtPts;
    gmlListInstanceGC m_TgtFaces;
    omuVarrayPtr m_TgtElemFaces;
};

class prtFLineData
{
public:
    prtFLineData();

    brpHitRecord* m_pStartVertex;
    gslPoint m_StartPt;
    gmlInstanceGC m_StartFace;
    omuVarrayInt m_StartElemFace;
    //1) entType = BmeFace
    //2) instanceId
    //3) combinedId (elementId + faceId)
    //4) surfType 

    brpHitRecord* m_pEndVertex;
    gslPoint m_EndPt;
    gmlInstanceGC m_EndFace;
    omuVarrayInt m_EndElemFace;

    uint m_EdgeGCId;
};

//This class is being used for attachment lines
//the same datastructure can be used for other features
//however, some datamembers are specific for attachment lines
//and could not really be separated from this class
class prtFSurfsPointsMappingData
{
public:
    prtFSurfsPointsMappingData() {};

    bool m_SourceEntities; //true if source, false for target
    omuVarrayPtr m_Vertices;
    uint m_InstanceId;

    //either geometry faces or element faces
    //these maps or just for faster look-up
    omiBlkBitVect m_GeomFaceIds;
    omiBlkBitVect m_ElemIdFaceId; //comb id

    //either geometry faces or element faces
    gmlListInstanceGC m_GeomFaces;
    omuVarrayInt m_ElemFaces;
    //1) entType = BmeFace
    //2) instanceId
    //3) combinedId (elementId + faceId)
    //4) surfType 
};

class prtFAttPtNodeData
{
public:
    prtFAttPtNodeData();

    uint m_InstanceId;

    const gmlVertexGI* m_pAttPt;
    int m_NodeNumber;
    gslPoint m_NodeCoords;
};

class prtFAttLineNodeData
{
public:
    prtFAttLineNodeData();

    uint m_InstanceId;

    const gmlCoedgeGI* m_pAttLine;
    int m_StartNodeNumber;
    gslPoint m_StartNodeCoords;
    int m_EndNodeNumber;
    gslPoint m_EndNodeCoords;
};

class prtFAttPtsOnEdgeData
{
public:
    prtFAttPtsOnEdgeData();

    gmlCoedgeGI* m_pCoedge; //can't make it const as cax methods work on non-const
    cowListDouble m_Parameters;
    gslArrayPoint m_Points;
    cowListInt m_NumPatternPtsPerParam; //ONLY in case of a pattern, the number
                                         //of points per parameter; it is populated
                                         //while getting points on faces orthogonally                                         

    const gmlFaceGI* m_pFaceBoundedByCoedge; //to be populated later
    int m_InstanceID;
};

//this class is used during attachment lines creation
//while reading data from input files
class prtFDiscreteLineSegment
{
public:
    prtFDiscreteLineSegment();

    int m_LineLabel;

    gslPoint m_SrcPoint; //first point coordinates
    gslPoint m_TgtPoint; //second point coordinates

    rgnKRegion* m_pSrcRegion; //surface 1
    rgnKRegion* m_pTgtRegion; //surface 2

    //to be filled by prtFAttachmentLines
    //callee should not provide this data
    int m_SrcPointLabel;
    int m_TgtPointLabel;
};

//return map of line label, edge descriptor

#endif