/*   -*- mode: c++ -*-   */
#ifndef ftrTypeTable_h
#define ftrTypeTable_h

// Begin local includes

#include <typTypeTables.h>
#include <typArchitecture.h>
#include <ftrFacilityTag.h>

#define TYP_TIX_ftrFeature		((TYP_FAC_ftr << 16) | 0x0001)
#define TYP_TIX_ftrEvaluatedDataTable	((TYP_FAC_ftr << 16) | 0x0002)
#define TYP_TIX_ftrFeatParamVarray	((TYP_FAC_ftr << 16) | 0x0003)
#define TYP_TIX_ftrFeatureList         ((TYP_FAC_ftr << 16) | 0x0004)
#define TYP_TIX_ftrFeatureTable	((TYP_FAC_ftr << 16) | 0x0005)
#define TYP_TIX_ftrMatrixTable         ((TYP_FAC_ftr << 16) | 0x0006)
#define TYP_TIX_ftrPrimaryObject       ((TYP_FAC_ftr << 16) | 0x0007)
#define TYP_TIX_ftrEvaluatedData       ((TYP_FAC_ftr << 16) | 0x0008)
#define TYP_TIX_ftrEvaluatedDataVarray ((TYP_FAC_ftr << 16) | 0x0009)
#define TYP_TIX_ftrSuppressArray       ((TYP_FAC_ftr << 16) | 0x000A)
#define TYP_TIX_ftrFeatParam           ((TYP_FAC_ftr << 16) | 0x000B)
#define TYP_TIX_ftrEvaluatedRep        ((TYP_FAC_ftr << 16) | 0x000C)
#define TYP_TIX_ftrCommandTable        ((TYP_FAC_ftr << 16) | 0x000D)
#define TYP_TIX_ftrCommand             ((TYP_FAC_ftr << 16) | 0x000E)
#define TYP_TIX_ftrMeshTable           ((TYP_FAC_ftr << 16) | 0x0010)
#define TYP_TIX_ftrEvaluatedDatum      ((TYP_FAC_ftr << 16) | 0x0011)
#define TYP_TIX_ftrAdoFeatureList      ((TYP_FAC_ftr << 16) | 0x0012)


extern typArchCompEntry ftrArchEntry();


#endif
