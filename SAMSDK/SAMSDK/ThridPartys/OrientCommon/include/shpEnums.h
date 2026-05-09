/*   -*- mode: c++ -*-   */
#ifndef shpEnums_h
#define shpEnums_h

// Begin local includes
#include <omuPrimEnum.h>

enum shpSuppDataPairEnm
{
    shp_START = 0,
    shp_LINE,
    shp_CIRCL,
    shp_PARAB,
    shp_Invalid
};

typedef omuPrimEnum<shpSuppDataPairEnm, 1> shpSuppDataPairEnmPE;

enum shpAnalyticRigidSurfEnm
{
    shp_SEGMENTSS, // 2D Axisymmetric
    shp_SEGMENTSE, // 2D Extrusion
    shp_CYLINDER,
    shp_REVOLUTION
};
typedef omuPrimEnum<shpAnalyticRigidSurfEnm, 1> shpAnalyticRigidSurfEnmPE;

#endif /* shpEnums_h */