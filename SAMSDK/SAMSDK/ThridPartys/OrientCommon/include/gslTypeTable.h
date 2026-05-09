/*   -*- mode: c++ -*-   */
#ifndef gslTypeTable_h
#define gslTypeTable_h

// Begin local includes

#include <typTypeTables.h>
#include <typArchitecture.h>
#include <gslFacilityTag.h>

#define TYP_TIX_gslPoint	((TYP_FAC_gsl << 16) | 0x0001)
#define TYP_TIX_gslMatrix	((TYP_FAC_gsl << 16) | 0x0002)
#define TYP_TIX_gslVector	((TYP_FAC_gsl << 16) | 0x0003)
#define TYP_TIX_gslPlane       ((TYP_FAC_gsl << 16) | 0x0004)
#define TYP_TIX_gslDot         ((TYP_FAC_gsl << 16) | 0x0005)
#define TYP_TIX_gslStLine      ((TYP_FAC_gsl << 16) | 0x0006)
#define TYP_TIX_gslBBox      	((TYP_FAC_gsl << 16) | 0x0007)
#define TYP_TIX_gslSegment     ((TYP_FAC_gsl << 16) | 0x0008)
#define TYP_TIX_gslArrayPoint  ((TYP_FAC_gsl << 16) | 0x0009)
#define TYP_TIX_gslLineArray   ((TYP_FAC_gsl << 16) | 0x000A)
#define TYP_TIX_gslModelSegment  ((TYP_FAC_gsl << 16) | 0x000B)
#define TYP_TIX_gslModelSegmentArray  ((TYP_FAC_gsl << 16) | 0x000C)
#define TYP_TIX_gslPlaneArray  ((TYP_FAC_gsl << 16) | 0x000D)
#define TYP_TIX_gslDotArray    ((TYP_FAC_gsl << 16) | 0x000E)

extern typArchCompEntry gslArchEntry();

#endif
