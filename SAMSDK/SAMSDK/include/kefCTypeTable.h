/*   -*- mode: c++ -*-   */
#ifndef kefCTypeTable_h
#define kefCTypeTable_h

// Begin local includes

#include <typTypeTables.h>
#include <typArchitecture.h>
#include <kefCFacilityTag.h>



extern typArchCompEntry kefCArchEntry();

#define TYP_TIX_kefCEngineeringFeatures     ((TYP_FAC_kefC << 16) | 0x1)
#define TYP_TIX_kefCInertia                 ((TYP_FAC_kefC << 16) | 0x2)
#define TYP_TIX_kefCInertiaContainer        ((TYP_FAC_kefC << 16) | 0x3)
#define TYP_TIX_kefCPointMassInertia        ((TYP_FAC_kefC << 16) | 0x4)
#define TYP_TIX_kefCHeatCapacitance         ((TYP_FAC_kefC << 16) | 0x5)
#define TYP_TIX_kefCCrack                   ((TYP_FAC_kefC << 16) | 0x6)
#define TYP_TIX_kefCCrackContainer          ((TYP_FAC_kefC << 16) | 0x7)
#define TYP_TIX_kefCContourIntegral         ((TYP_FAC_kefC << 16) | 0x8)
#define TYP_TIX_kefCSpring                  ((TYP_FAC_kefC << 16) | 0x9)
#define TYP_TIX_kefCSpringToGround          ((TYP_FAC_kefC << 16) | 0xA)
#define TYP_TIX_kefCTwoPointSpring          ((TYP_FAC_kefC << 16) | 0xB)
#define TYP_TIX_kefCSpringContainer         ((TYP_FAC_kefC << 16) | 0xC)
#define TYP_TIX_kefCNonstructuralMass       ((TYP_FAC_kefC << 16) | 0xD)
#define TYP_TIX_kefCFastener                ((TYP_FAC_kefC << 16) | 0xE)
#define TYP_TIX_kefCFastenerContainer       ((TYP_FAC_kefC << 16) | 0xF)
#define TYP_TIX_kefCPointFastener           ((TYP_FAC_kefC << 16) | 0x10)
#define TYP_TIX_kefCDiscreteFastener        ((TYP_FAC_kefC << 16) | 0x11)
#define TYP_TIX_kefCXFEMCrack               ((TYP_FAC_kefC << 16) | 0x12)

#endif