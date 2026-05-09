/* -*- mode: c++ -*- */
#ifndef prtFSymConst_h
#define prtFSymConst_h

//
// Begin Local Includes
//
#include <omuPrimEnum.h>

enum prtFAttachmentDotsType
{
    prtF_DOTS_POINTS,
    prtF_DOTS_TWOPOINTS,
    prtF_DOTS_OFFSETEDGE
};

enum prtFAttachmentLinesType
{
    prtF_LINES_POINTS,
    prtF_LINES_DISCRETE
};

enum prtFProjectionMethod
{
    prtF_PROJECT_BY_PROXIMITY,
    prtF_PROJECT_BY_DIRECTION
};

enum prtFDotsDistributionType
{
    //DN: needs to change
    prtF_NUM_DOTS_ALONG_DIR,
    prtF_AUTO_SPACING,
    prtF_NUM_DOTS_BET_DOTS
};

enum prtFProjectionLayers
{
    prtF_LAYERS_ONE,
    prtF_LAYERS_ALL,
    prtF_LAYERS_NUM,
    prtF_LAYERS_DISTANCE
};

typedef omuPrimEnum<prtFAttachmentDotsType,1> prtFAttachmentDotsTypeConst;
typedef omuPrimEnum<prtFAttachmentLinesType,1> prtFAttachmentLinesTypeConst;
typedef omuPrimEnum<prtFProjectionMethod,1> prtFProjectionMethodConst;
typedef omuPrimEnum<prtFDotsDistributionType,1> prtFDotsDistributionTypeConst;
typedef omuPrimEnum<prtFProjectionLayers,1> prtFProjectionLayersConst;

#endif
