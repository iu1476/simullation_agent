/*   -*- mode: c++ -*-   */
#ifndef skcTypeTable_h
#define skcTypeTable_h

// Begin local includes

#include <typTypeTables.h>
#include <typArchitecture.h>
#include <skcFacilityTag.h>


#define TYP_TIX_skcSketch		((TYP_FAC_skc << 16) | 0x0001)
#define TYP_TIX_skcDisplayOptions      ((TYP_FAC_skc << 16) | 0x0002)
#define TYP_TIX_skcVertex		((TYP_FAC_skc << 16) | 0x0003)
#define TYP_TIX_skcGeom		((TYP_FAC_skc << 16) | 0x0004)
#define TYP_TIX_skcLine		((TYP_FAC_skc << 16) | 0x0005)
#define TYP_TIX_skcDim	                ((TYP_FAC_skc << 16) | 0x0006)
#define TYP_TIX_skcDimObl		((TYP_FAC_skc << 16) | 0x0007)
#define TYP_TIX_skcArc                 ((TYP_FAC_skc << 16) | 0x0008)
#define TYP_TIX_skcEntity              ((TYP_FAC_skc << 16) | 0x0009)
#define TYP_TIX_skcRelation            ((TYP_FAC_skc << 16) | 0x000A)
#define TYP_TIX_skcConstraint          ((TYP_FAC_skc << 16) | 0x000B)
#define TYP_TIX_skcCircle              ((TYP_FAC_skc << 16) | 0x000C)
#define TYP_TIX_skcEllipse             ((TYP_FAC_skc << 16) | 0x000D)
#define TYP_TIX_skcDimHor              ((TYP_FAC_skc << 16) | 0x000E)
#define TYP_TIX_skcDimVer              ((TYP_FAC_skc << 16) | 0x000F)
#define TYP_TIX_skcDimRad              ((TYP_FAC_skc << 16) | 0x0010)
#define TYP_TIX_skcConstructionLine    ((TYP_FAC_skc << 16) | 0x0011)
#define TYP_TIX_skcConstructionCircle  ((TYP_FAC_skc << 16) | 0x0012)
#define TYP_TIX_skcDimAng              ((TYP_FAC_skc << 16) | 0x0013)  
#define TYP_TIX_skcNewPlacement        ((TYP_FAC_skc << 16) | 0x0014)
#define TYP_TIX_skcSpline              ((TYP_FAC_skc << 16) | 0x0015)
#define TYP_TIX_skcNurb                ((TYP_FAC_skc << 16) | 0x0016)
#define TYP_TIX_skcDimDist             ((TYP_FAC_skc << 16) | 0x0017)
#define TYP_TIX_skcParameter           ((TYP_FAC_skc << 16) | 0x0018)

extern typArchCompEntry skcArchEntry();

#endif