/* -*- mode: c++ -*- */
#ifndef ptsKUtils_h
#define ptsKUtils_h

// Begin Local Includes.


//
// Includes
//

//
// Begin local includes
//
#include <caxEnum.h>
#include <bmeTypes.h>
#include <QString>
#include <cowListDouble.h>
#include <cowListString.h>
#include <cowMapString2Double.h>
#include <cowMapString2String.h>
#include <ftrFeatureType.h>
/* todo
#include <dtuDatum.h>
#include <gdySymConst.h>
*/
#include <gmlIFace.h>
#include <gmlInstanceGC.h>
#include <gmlBoolMap.h>
/* todo
#include <odiKModelShortcut.h>
*/
#include <omuVarrayInt.h>
#include <omuVarrayPtr.h>
#include <ptsKSymConst.h>
#include <skeTypes.h>
#include <ptoKPartRepository.h>
/* todo
#include <prtCSymConst.h>
*/
#include <gslPoint.h>

//
// Forward declarations
//

class basNewModel;
class bmgHitRecord;
class brpImportHolder;
class brpFaceInterfaceObj;
class dtmFPlane;
class dtuDatum;
class dtuDatumAxis;
class dtuDatumPlane;
class dtuDatumPoint;
class ftrFeatureList;
class ftrPrimaryObject;
class gcuTransform;
class gdyCompositeHitSet;
class gmlCoedgeGI;
class gmlInterestingPoint;
class gmlVertexGI;
class gmuPlane;
class gslDot;
class gslPlane;
class gslPoint;
class gslStLine;
class gslVector;
class odiKModel;
class omuArguments;
class prtFAttachmentDots;
class prtFAttachmentLines;
class prtFDot;
class prtFMappingCurve;
class ptoKPart;
class rgnCSetData;
class gmlBaseSketch;
class skeSketch;
class utiCoordCont3D;
class gmlGCBitVect;
//
// Class definition
//


// Feature creation methods moved from the Part module



/// create a first solid extrusion feature
int ptsKCreateExtrude(
    ptoKPart& part,
    gmlBaseSketch&,                 ///< sketch
    const double,		 ///< depth
    bool twist = false,		 ///<Is there a twist   
    double pitch = 0.0,	 ///<Twist angle
    bool draft = false,		 ///<Is there a draft
    double draftAngle = 0.0);	 ///<Draft angle

/// create a first shell extrusion feature
int ptsKCreateShellExtrude(
    ptoKPart& part,
    gmlBaseSketch& sketch,          ///< sketch
    const double param,          ///< depth
    bool twist = false,		 ///<Is there a twist   
    double pitch = 0.0,	 ///<Twist angle
    bool draft = false,		 ///<Is there a draft
    double draftAngle = 0.0);	 ///<Draft angle

/* todo
/// create a first solid revolved feature
int ptsKCreateRevolve(
    ptoKPart& part,
    gmlBaseSketch&,                     ///< sketch
    const double,                  ///< angle in degrees
    bool flip_revolve_dir = false,       ///< Is the direction of the revolve same or opp to conv. 
    bool has_pitch = false,	    ///< is there a pitch?
    double pitch = 0.0,		    ///< Pitch 
    bool flip_pitch_dir = true,    ///< Pitch is in same direction as centerline
    bool coil_like = false);     ///< Revolved like a coil or like a screw

/// create a first shell revolved feature
int ptsKCreateShellRevolve(
    ptoKPart& part,
    gmlBaseSketch&,                     ///< sketch
    const double,                   ///< angle in degrees
    bool flip_revolve_dir = false,       ///< Is the direction of the revolve same or opp to conv. 
    bool has_pitch = false,	    ///< is there a pitch?
    double pitch = 0.0,		    ///< Pitch 
    bool flip_pitch_dir = true,          ///< Pitch is in same direction as centerline
    bool coil_like = false);

/// create a first solid sweep feature
int ptsKCreateSweep(
    ptoKPart& part,
    gmlBaseSketch&,                     ///< sketched profile
    gmlBaseSketch&);                    ///< sketched path

/// create a first shell sweep feature
int ptsKCreateShellSweep(
    ptoKPart& part,
    gmlBaseSketch&,                     ///< sketched profile
    gmlBaseSketch&);                    ///< sketched path

/// create a first blank feature
int ptsKCreateBlank(
    ptoKPart& part,
    brpImportHolder&,           ///< file name
    ptsKPartDimensionalityConst,
    ptsKAnalysisTypeConst,
    int partNum,
    bool combineBodies, bool stitchAfterCombine, double stitchTol,
    double scale,
    caxGMType shapeState,
    uint heal,
    bool removePeriodicEdges = false);

/// reimport blank
bool
ptsKReimportBlank(ptoKPart& part,
    brpImportHolder& acisObj,
    ptsKPartDimensionalityConst dtype,
    int partNum,
    double scale,
    bool removeRedundantFaces,
    bool removePeriodicEdges, //for Solidworks set removeRedundantFaces to false and removePeriodicEdges to true
    gmlBoolMapHld& boolMapHld);

/// create a blind cut feature
int ptsKCreateCutExt(
    ptoKPart& part,
    gmlBaseSketch&,                     ///< sketch
    gslPlane&,                      ///< target plane
    gslStLine&,                     ///< up direction
    gmlSketchOrientation,                 ///< right, left, top, bottom
    const double,                   ///< depth
    bool twist = false,		 ///<Is there a twist   
    double pitch = 0.0,	 ///<Twist angle
    bool draft = false,		 ///<Is there a draft
    double draftAngle = 0.0,     ///<Draft angle
    bool extdir_flip = false);	  ///< Is extrude dir same as conv

/// create a thru all cut feature
int ptsKCreateCutExt(
    ptoKPart& part,
    gmlBaseSketch&,                     ///< sketch
    gslPlane&,                      ///< target plane
    gslStLine&,                     ///< up direction
    gmlSketchOrientation,                ///< right, left, top, bottom
    bool twist = false,		 ///<Is there a twist   
    double pitch = 0.0,	 ///<Twist angle
    bool draft = false,		 ///<Is there a draft
    double draftAngle = 0.0,    	   ///<Draft angle
    bool extdir_flip = false);	  ///< Is extrude dir same as conv

/// create a up-to-face cut feature
int ptsKCreateCutExt(
    ptoKPart& part,
    gmlBaseSketch&,                     ///< sketch
    gslPlane&,                      ///< target plane
    gslStLine&,                     ///< up direction
    gmlSketchOrientation,                 ///< right, left, top, bottom
    const gmlFaceGI&,              ///< to-face
    bool twist = false,		    ///<Is there a twist   
    double pitch = 0.0,	    ///<Twist angle
    bool draft = false,		    ///<Is there a draft
    double draftAngle = 0.0,	    ///<Draft angle
    bool extdir_flip = false);	  ///< Is extrude dir same as conv

/// create a blind solid protrusion feature
int ptsKCreateSolidProtrusionExt(
    ptoKPart& part,
    gmlBaseSketch&,                     ///< sketch
    gslPlane&,                      ///< target plane
    gslStLine&,                     ///< up direction
    gmlSketchOrientation,                 ///< right, left, top, bottom
    const double,                    ///<height
    bool twist = false,              ///<Is there a twist?
    double pitch = 0.0,          ///<, Twist Angle
    bool draft = false,              ///<Is there a Draft 
    double draftAngle = 0.0,           ///<Draft angle
    bool extdir_flip = false,         ///< Is extrude dir same as conv
    bool keep_internal_boundaries = false);	///<Is boundary kept  

/// create a up-to-face solid protrusion feature
int ptsKCreateSolidProtrusionExt(
    ptoKPart& part,
    gmlBaseSketch&,                     ///< sketch
    gslPlane&,                      ///< target plane
    gslStLine&,                     ///< up direction
    gmlSketchOrientation,                 ///< right, left, top, bottom
    const gmlFaceGI&,		    ///< to-face
    bool twist = false,		    ///<Is there a twist   
    double pitch = 0.0,	    ///<Twist angle
    bool draft = false,		    ///<Is there a draft
    double draftAngle = 0.0,	    ///<Draft angle
    bool extdir_flip = false,
    bool keep_internal_boundaries = false);	  ///< Is extrude dir same as conv

/// create a swept solid protrusion feature
int
ptsKCreateCommonSweep
(
    ptoKPart& part,
    ftrFeatureType& ftype,
    gmlBaseSketch* pathSketch,						///< path sketch
    gslPlane* pathPlane,								///< path target plane
    gslStLine* pathUpdirn,							///< path up direction
    gmlSketchOrientation		pathOrientation,					///< right, left, top, bottom

    gmlGCBitVect& pathEdges,           ///  path  edge sequence

    gmlBaseSketch* profileSketch,		///< profile sketch
    gslPlane* profilePlane,		///< profile target plane
    gslStLine* profileUpdirn,		///< profile up direction
    gmlSketchOrientation 		profileOrientation,		///< right, left, top, bottom

    gmlFaceGI* profileFace,					///  profile Face
    gmlGCBitVect& profileEdges,					///  path  edge sequence

    bool						isTwistPresent = false,						///< Is there a twist   
    double						pitch = 0.0,						///< Twist angle
    bool						isDraftPresent = false,						///< Is there a scale
    double						draftAngle = 0.0,                ///< Scale Factor
    bool                        reverseSweepDirection = false,
    bool                        isProfileNormalRigid = false,
    bool						keep_internal_boundaries = false
);
/// create a blind shell protrusion feature
int ptsKCreateShellProtrusionExt(
    ptoKPart& part,
    gmlBaseSketch&,                     ///< sketch
    gslPlane&,                      ///< target plane
    gslStLine&,                     ///< up direction
    gmlSketchOrientation,                 ///< right, left, top, bottom
    const double,                   ///< height
    bool twist = false,		    ///<Is there a twist   
    double pitch = 0.0,	    ///<Twist angle
    bool draft = false,		    ///<Is there a draft
    double draftAngle = 0.0,	    ///<Draft angle
    bool extdir_flip = true,	  ///< Is extrude dir same as conv
    bool keep_internal_boundaries = false);

/// create a up-to-face shell protrusion feature
int ptsKCreateShellProtrusionExt(
    ptoKPart& part,
    gmlBaseSketch&,                     ///< sketch
    gslPlane&,                      ///< target plane
    gslStLine&,                     ///< up direction
    gmlSketchOrientation,                 ///< right, left, top, bottom
    const gmlFaceGI&,              ///< to-face
    bool twist = false,		    ///<Is there a twist   
    double pitch = 0.0,	    ///<Twist angle
    bool draft = false,		    ///<Is there a draft
    double draftAngle = 0.0,	    ///<Draft angle
    bool extdir_flip = true,	  ///< Is extrude dir same as conv
    bool keep_internal_boundaries = false);


/// Create an solid loft feature
int ptsKCreateSolidLoft(
    ptoKPart& part,
    gmlBaseSketch** sk,                         ///< sketch
    gcuTransform** pl,                       ///< Placements
    prtFSectionTangencyEnm* tanspecs,       ///< Tangency Specs
    gslStLine** tangent,                    ///< Tangents
    const double* tanfactor,                   ///< Tangent scaling factors
    prtFMappingCurve** mapcurves,            ///< Mapping Curve
    int numSecs,                            ///<number of loft sections
    int numMaps                        ///< Number of Mapping Curves
);

/// Create an shell loft feature
int ptsKCreateShellLoft(
    ptoKPart& part,
    gmlBaseSketch**,                     ///< sketch
    gcuTransform**,                ///< Placements
    prtFSectionTangencyEnm*,       ///< Tangency Specs
    gslStLine**,                    ///< Tangents
    const double*,                   ///< Tangent scaling factors
    prtFMappingCurve**,             ///< Mapping Curve
    int numSecs,                    ///<number of loft sections
    int numMaps                    ///> Number of Mapping Curves
);

/// Create an cut loft feature
int ptsKCreateCutLoft(
    ptoKPart& part,
    gmlBaseSketch**,                     ///< sketch
    gcuTransform**,                ///< Placements
    prtFSectionTangencyEnm*,       ///< Tangency Specs
    gslStLine**,                    ///< Tangents
    const double*,                   ///< Tangent scaling factors
    prtFMappingCurve**,             ///< Mapping Curve
    int numSecs,                    ///<number of loft sections
    int numMaps                    ///> Number of Mapping Curves
);


/// Creat new loft
int ptsKCreateSkinLoft(
    ptoKPart& part,
    int numSections,
    const gmlListInstanceGC* section_geoms,
    bool path_defined,
    bool virtual_guides,
    int numPaths,
    const gmlListInstanceGC* path,
    bool angle_defined,
    prtFTangencyEnm startcond,
    double start_angle,
    double start_mag,
    prtFTangencyEnm endcond,
    double end_angle,
    double end_mag,
    ftrFeatureType,
    bool keep_internal_boundaries = false
);


/// create a blind cut feature
int ptsKCreateCutRev(
    ptoKPart& part,
    gmlBaseSketch&,                     ///< sketch
    gslPlane&,                      ///< target face
    gslStLine&,                     ///< up direction
    gmlSketchOrientation,                 ///< right, left, top, bottom
    const double,                     ///< angle
    const bool flip_revolve_dir = false,    ///< Is the direction of the revolve same or opp to conv   
    const bool has_pitch = false,     ///< has pitch or not
    const double pitch = 0.0,        ///<pitch distance
    const bool flip_pitch_dir = false,     ///< Pitch is in same direction as centerline
    const bool coil_like = false);

/// create a blind solid protrusion feature
int ptsKCreateSolidProtrusionRev(
    ptoKPart& part,
    gmlBaseSketch&,                     ///< sketch
    gslPlane&,                      ///< target face
    gslStLine&,                     ///< up direction
    gmlSketchOrientation,                 ///< right, left, top, bottom
    const double,                    ///< angle
    const bool flip_revolve_dir = false,    ///< Is the direction of the revolve same or opp to conv  
    const bool has_pitch = false,    ///< has pitch or not
    const double pitch = 0.0,        ///<pitch distance
    const bool flip_pitch_dir = false,     ///< Pitch is in same direction as centerline
    const bool coil_like = false,
    bool keep_internal_boundaries = false);

/// create a blind shell protrusion feature
int ptsKCreateShellProtrusionRev(
    ptoKPart& part,
    gmlBaseSketch&,                     ///< sketch
    gslPlane&,                      ///< target face
    gslStLine&,                     ///< up direction
    gmlSketchOrientation,                 ///< right, left, top, bottom
    const double,                   ///< angle
    const bool flip_revolve_dir = false,    ///< Is the direction of the revolve same or opp to conv  
    const bool has_pitch = false,    ///< has pitch or not

    const double pitch = 0.0,        ///<pitch distance
    const bool flip_pitch_dir = false,     ///< Pitch is in same direction as centerline
    const bool coil_like = false,
    bool keep_internal_boundaries = false);


/// create a shell cut feature: body partition
int ptsKCreateShellCutRev(
    ptoKPart& part,
    gmlBaseSketch&,                     ///< sketch
    gslPlane&,                      ///< target face
    gslStLine&,                     ///< up direction
    gmlSketchOrientation,                 ///< right, left, top, bottom
    const double,                     ///< angle
    const bool flip_revolve_dir = false,    ///< Is the direction of the revolve same or opp to conv  
    const bool has_pitch = false,    ///< has pitch or not
    const double pitch = 0.0,        ///<pitch distance
    const bool flip_pitch_dir = false,     ///< Pitch is in same direction as centerline
    const bool coil_like = false);

/// create a blend (round) feature
int ptsKCreateRound(
    ptoKPart& part,
    int,                           ///< nmr (co)edges
    const gmlCoedgeGI* [],           ///< array of coedges
    int,                           ///< nmr verts
    const gmlVertexGI* [],           ///< array of verts
    double);                         ///< blend radius

/// create a blend (chamfer) feature
int ptsKCreateChamfer(
    ptoKPart& part,
    int,                           ///< nmr (co)edges
    const gmlCoedgeGI* [],           ///< array of coedges
    double);                         ///< chamfer range

/// create a blind hole feature
int ptsKCreateHole(
    ptoKPart& part,
    const gmuPlane&,                ///< target face
    double,                          ///< diam
    const gmlCoedgeGI&,             ///< 1st coedge
    double,                          ///< 1st offset
    const gmlCoedgeGI&,             ///< 2nd coedge
    double,                          ///< 2nd offset
    double);                         ///< depth

/// create a thru hole feature
int ptsKCreateHole(
    ptoKPart& part,
    const gmuPlane&,                ///< target face
    double,                          ///< diam
    const gmlCoedgeGI&,             ///< 1st coedge
    double,                          ///< 1st offset
    const gmlCoedgeGI&,             ///< 2nd coedge
    double);                         ///< 2nd offset

/// create a blind hole feature
int ptsKCreateHole(
    ptoKPart& part,
    const dtmFPlane&,               ///< target plane
    double,                          ///< diam
    const gmlCoedgeGI&,             ///< 1st coedge
    double,                          ///< 1st offset
    const gmlCoedgeGI&,             ///< 2nd coedge
    double,                          ///< 2nd offset
    double);                         ///< depth

/// create a thru hole feature
int ptsKCreateHole(
    ptoKPart& part,
    const dtmFPlane&,                ///< target plane
    double,                          ///< diam
    const gmlCoedgeGI&,             ///< 1st coedge
    double,                          ///< 1st offset
    const gmlCoedgeGI&,             ///< 2nd coedge
    double);                         ///< 2nd offset

/// create a planar hole on XY plane
int ptsKCreateHole(
    ptoKPart& part,
    double,                          ///< radius
    const gmlCoedgeGI&,             ///< 1st coedge
    double,                          ///< 1st offset
    const gmlCoedgeGI&,             ///< 2nd coedge
    double);                         ///< 2nd offset

int ptsKAttachmentPtsFromPts(
    ftrPrimaryObject& part,
    const QString& iFtrName,
    int num_dots,
    gslDot** dots,
    omuVarrayPtr& iGeomFaces,
    const gdyCompositeHitSet* ipElementFaces = NULL,
    ptsKPointProjectionEnm iProjectionMethod = ptsK_ProjByProximity,
    const gslDot* ipProjStartDot = NULL,
    const gslDot* ipProjEndDot = NULL,
    const QString& iSetName = "NULL");

int ptsKAttachmentPtsBet2Pts(
    ftrPrimaryObject& iPrimaryObj,
    const QString& iFtrName,
    gslDot* ipStartPt,
    gslDot* ipEndPt,
    prtCPointDistributionEnm iPointCreationMethod,
    double iSpacing,
    omuVarrayPtr& iGeomFaces,
    const gdyCompositeHitSet* ipElementFaces = NULL,
    gslStLine* ipDirection = NULL,
    bool iFlipDirection = false,
    int iNumPtsAlongDir = 0,
    int iNumPtsBetPts = 0,
    bool iPtAtStartPt = true,
    bool iPtAtEndPt = true,
    ptsKPointProjectionEnm iProjectionMethod = ptsK_ProjByProximity,
    const gslDot* ipProjStartDot = NULL,
    const gslDot* ipProjEndDot = NULL,
    const QString& iSetName = "NULL");

int ptsKAttachmentPtsOffsetFromEdges(
    ftrPrimaryObject& iPrimaryObj,
    const QString& iFtrName,
    prtCPointLayoutEnm iPointLayoutMethod,
    int iInstanceId,
    omuVarrayPtr& iGeomEdges,
    const gmlVertexGI* ipStartVertex,
    const gmlFaceGI* ipGeomRefFace,
    omuVarrayPtr& iGeomProjFaces,
    //gdyCompositeHitSet *ipElementEdges = NULL,
    //gdyHitRecord *ipRefElement = NULL,
    const gdyCompositeHitSet* ipProjElemFaces = NULL,
    prtCPatternEnm iPatternMethod = prtC_Pattern_Orthogonally,
    bool iFlipDir = false,
    prtCSpacingOptions iSpacingMethod = prtC_AUTO_FIT,
    int iNumPts = 0.0,
    double iSpacingBetPts = 0.0,
    double iOffsetFromStartPt = 0.0,
    double iOffsetFromEndPt = 0.0,
    int iNumRows = 0,
    double iSpacingBetRows = 0.0,
    double iInitialRowOffset = 0.0,
    const gslDot* ipPatternStartPt = NULL,
    const gslDot* ipPatternEndPt = NULL,
    ptsKPointProjectionEnm iProjectionMethod = ptsKProjByProximity,
    const gslDot* ipProjStartDot = NULL,
    const gslDot* ipProjEndDot = NULL,
    const QString& iSetName = "NULL");

int ptsKAttachmentLines(
    ftrPrimaryObject& iPrimaryObj,
    const QString& iFtrName,
    int iNumDots,
    gslDot** ipDots,
    omuVarrayPtr& iSrcGeomFaces,
    omuVarrayPtr& iTgtGeomFaces,
    bool iFlipSrcToTgtProjDir,
    gdyCompositeHitSet* ipSrcElementFaces = NULL,
    gdyCompositeHitSet* ipTgtElementFaces = NULL,
    ptsKPointProjectionEnm iSrcProjectionMethod = ptsK_ProjByProximity,
    const gslDot* ipSrcProjStartDot = NULL,
    const gslDot* ipSrcProjEndDot = NULL,
    prtCLineCreationOptions iSrcToTgtProjMethod = prtCProjectByNumber,
    int iTgtNumProjections = 0,
    double iTgtDistProjection = 0.0,
    const QString& iSetName = "NULL");

int ptsKDiscreteAttachmentLines(
    ftrPrimaryObject& iPrimaryObj,
    const QString& iFtrName,
    omuVarrayPtr& iDiscreteLines, //array of prtFDiscreteLinesData
    const QString& iSetName = "NULL");

bool ptsKProjectPoints(
    ftrFeatureList* ipFlist,
    prtFAttachmentDots* ipFtr,
    ptsKPointProjectionEnm iProjectionMethod,
    omuVarrayPtr& iGeomFaces,
    const gdyCompositeHitSet* ipElementFaceHS,
    const gslDot* ipProjStartDot = NULL,
    const gslDot* ipProjEndDot = NULL);

bool ptsKSetPatternData(
    ftrFeatureList* ipFlist,
    prtFAttachmentDots* ipFtr,
    prtCPatternEnm iPatternMethod,
    int iNumRows,
    double iSpacingBetRows,
    double iInitialRowOffset,
    int iRefFaceInstId,
    const gmlFaceGI* ipGeomRefFace = NULL,
    const gslDot* ipPatternStartPt = NULL,
    const gslDot* ipPatternEndPt = NULL);

/// create a wire (join the 2 dots) feature
int ptsKCreateWireFromDots(
    ptoKPart& part,
    gslDot* p1,
    gslDot* p2);


/// create first anal surf extrude feature
int ptsKCreateAnalyticRigidSurfExtrude(
    ptoKPart& part,                    ///< empty part
    gmlBaseSketch&,                        ///< sketch
    double);                            ///< depth(for display purposes only)

/// create first anal surf revolve feature
int ptsKCreateAnalyticRigidSurfRevolve(
    ptoKPart& part,                    ///< empty part
    gmlBaseSketch&);                       ///< sketch

/// create first anal surf 2D feature
int ptsKCreateAnalyticRigidSurf2DPlanar(
    ptoKPart& part,                     ///< empty part
    gmlBaseSketch&);                        ///< sketch
    */


/// create a wire spline (join the n dots) feature
int ptsKCreateWireFromDots(
    ftrPrimaryObject& part,
    int num_dots,
    gslDot** points,
    bool merge_wire,
    ftrFeatureType,
    bool smooth_closed_spline, bool performBoolean);///< the last arg had effect only if its a spline and closed


/// create a rigid body reference point
int ptsKCreateRigidBodyPoint(
    ftrPrimaryObject& po,
    omuArguments& args
);
int ptsKCreateRigidBodyPoint(
    ftrPrimaryObject& po,
    int nodeLabel,
    const QString& instanceName,
    gslDot* dot
);
/*
/// split geometry part into lumps
int ptsKSplitIntoLumps(
    const ptoKPart& fromPart, ///< name
    ptoKPartRepository& partRepository,
    const QString& name, ///< root of new part names
    QString& firstName); ///< name of first part created

/// scale and mirror if needed
bool ptsKScaleAndMirror(ptoKPart& part,
    basNewModel& model,
    double scale,    /// homogeneous scale
    gslPlane plane, ///< plane to mirror about
    bool doMirror ///< if false, don't mirror about the plane
);

void ptsKGetAnalyticRigidPoints(
    const ptoKPart& part,
    cowListString& entityTypes,
    gslArrayPoint& points,
    ftrFeatureType& featureType,
    bool flip);


void ptsKGetAnalyticRigidPoints_OldSketch(
    const ptoKPart& part,
    cowListString& entityTypes,
    gslArrayPoint& points,
    ftrFeatureType& featureType,
    bool flip);


void ptsKGetAnalyticRigidPoints_NewSketch(
    const ptoKPart& part,
    cowListString& entityTypes,
    gslArrayPoint& points,
    ftrFeatureType& featureType,
    bool flip);


bool
ptsKCheckSketchValidityForAnalytic(const ptoKPart& part,
    const QString& instName,
    QString& error);

bool
ptsKCheckSketchValidityForAnalytic_OldSketch(const ptoKPart& part,
    const QString& instName,
    QString& error);

bool ptsKCheckSketchValidityForAnalytic_NewSketch(const ptoKPart& part, const QString& instName, QString& error);

///
// Creates a part with blank feature containing the given ACIS body.
//
// caxBody     - in - Acis body to be attached to the blank feature.
// partName    - in - Name of the part.
// featureDesc - in - Name of the feature or feature description.
// theory      - in - Theory associated with the part.
// partRepos   - in - Reference to the part repository.
//
bool ptsKCreatePart(const caxBODY& caxBody,
    const QString& partName,
    const QString& featureDesc,
    bdoTheory            theory,
    ptoKPartRepository& partRepos);

void ptsKGetPartCADParameters(const ptoKPart* part,
    cowListString& partNames,
    cowListString& attrNames,
    cowListDouble& attrValues,
    cowMapString2String& nameFullValueMap,
    cowMapString2Double& nameValueMap);

void ptsKGetModifiedPartCADParameters(cowMapString2Double& allValuesMap,
    omuPrimTuple& values,
    cowMapString2Double& modifiedMap);

void ptsKGetLinkedParts(const QString& currModelName,
    cowListString& currPartNames,
    cowListString& linkModelNames,
    cowListString& linkPartNames);

bool ptsKCreatePartByCopy(const QString& name,
    const ptoKPart& part,
    QString fromModelName,
    QString toModelName,
    bool linkUsingCopy,
    bool onlyMesh,
    bool errors = true);
    */

bool ptsKUpdateLinkedPart(const QString& modelName, const QString& partName);

/* todo
bool ptsKVerifyLinkedPart(const QString& modelName, const QString& partName);

void ptsKFixCmdHistory(const QString& modelName, const QString& name);

//Have to keep this method to avoid cyclic dependency of brp and ipe elsewhere
int ptsKConvertCompHitSetToHitRecords(const gdyCompositeHitSet* comp_set,
    omuVarrayPtr& hits);
    */

#endif