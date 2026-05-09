/*   -*- mode: c++ -*-   */
#ifndef shpTypeTable_h
#define shpTypeTable_h

// Begin local includes

#include <typTypeTables.h>
#include <typArchitecture.h>
#include <shpFacilityTag.h>


extern typArchCompEntry shpArchEntry();

#define TYP_TIX_shpAnalyticRigidSurfaceData   ((TYP_FAC_shp << 16) | 0x0001)
#define TYP_TIX_shpSuppDataPair               ((TYP_FAC_shp << 16) | 0x0002)
#define TYP_TIX_shpAnalyticSurfaceSegment     ((TYP_FAC_shp << 16) | 0x0003)
#define TYP_TIX_shpAnalyticSurfaceSegmentList ((TYP_FAC_shp << 16) | 0x0004)
#define TYP_TIX_shpAnalyticSurface            ((TYP_FAC_shp << 16) | 0x0005)

#define TYP_TIX_shpAnalyticSurfaceSegmentShortcut            ((TYP_FAC_shp << 16) | 0x0006)
#define TYP_TIX_shpAnalyticSurfaceSegmentIMPLSC            ((TYP_FAC_shp << 16) | 0x0007)
#define TYP_TIX_shpAnalyticSurfaceSegmentInAnalyticSurfaceSegmentListShortcut ((TYP_FAC_shp << 16) | 0x0008)
#define TYP_TIX_shpAnalyticSurfaceSegmentListShortcut ((TYP_FAC_shp << 16) | 0x0009)
#define TYP_TIX_shpAnalyticSurfaceSegmentListIMPLSC ((TYP_FAC_shp << 16) | 0x000a)
#define TYP_TIX_shpAnalyticSurfaceSegmentListInAnalyticSurfaceShortcut ((TYP_FAC_shp << 16) | 0x000b)
#define TYP_TIX_shpAnalyticSurfaceShortcut            ((TYP_FAC_shp << 16) | 0x000c)
#define TYP_TIX_shpAnalyticSurfaceIMPLSC            ((TYP_FAC_shp << 16) | 0x000d)

#endif
