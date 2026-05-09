/* -*- mode: c++ -*- */
//
// Begin Local Includes
//

#ifndef ptsKSymConst_h
#define ptsKSymConst_h

#include <caxEnum.h>
#include <omuPrimEnum.h>
#include <bdoTypes.h>
#include <gslUtils.h>
/* todo
#include <prtFModLoft.h>
*/
#include <prtFSkinLoft.h>


//
// Static variables
//

enum ptsKFlipEnm
{
    ptsK_NotFlipped = 0,
    ptsK_Flipped
};

enum ptsKShapeEnm
{
    ptsK_Undeformed = 0,
    ptsK_Deformed
};


enum ptsKEndConditionEnm
{
    ptsK_Blind = 0,
    ptsK_UpToFace,
    ptsK_ThroughAll
};

enum ptsKPointProjectionEnm
{
    ptsK_ProjByProximity = 0,
    ptsK_ProjByDirection
};

typedef omuPrimEnum<bdoSpace, 1>    ptsKPartDimensionalityConst;
typedef omuPrimEnum<bdoAnalysis, 1> ptsKAnalysisTypeConst;
typedef omuPrimEnum<ptsKFlipEnm, 1> ptsKFlipConst;
typedef omuPrimEnum<ptsKShapeEnm, 1> ptsKShapeConst;
typedef omuPrimEnum<caxGMType, 1> ptsKGMFormConst;
typedef omuPrimEnum<gslFacetingAccuracy, 1> ptsKFacetingAccuracyConst;
/* todo
typedef omuPrimEnum<prtFSectionTangencyEnm,1> ptsKSectionTangencyConst;
*/
typedef omuPrimEnum<ptsKEndConditionEnm, 1> ptsKEndConditionConst;
typedef omuPrimEnum<ptsKPointProjectionEnm, 1> ptsKPointProjectionConst;

#endif