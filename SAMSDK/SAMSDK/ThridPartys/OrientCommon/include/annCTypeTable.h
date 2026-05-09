/*   -*- mode: c++ -*-   */
#ifndef annCTypeTable_h
#define annCTypeTable_h

// Begin local includes

#include <typTypeTables.h>
#include <typArchitecture.h>
#include <annCFacilityTag.h>


extern typArchCompEntry annCArchEntry();

#define TYP_TIX_annCAnchor              ((TYP_FAC_annC << 16) | 0x1)
#define TYP_TIX_annCAnnotation          ((TYP_FAC_annC << 16) | 0x2)
#define TYP_TIX_annCAnnotationContainer ((TYP_FAC_annC << 16) | 0x3)
#define TYP_TIX_annCNamedAnchor         ((TYP_FAC_annC << 16) | 0x4)
#define TYP_TIX_annCText                ((TYP_FAC_annC << 16) | 0x5)
#define TYP_TIX_annCArrow               ((TYP_FAC_annC << 16) | 0x6)
#define TYP_TIX_annCViewportAnchor      ((TYP_FAC_annC << 16) | 0x7)
#define TYP_TIX_annCPoint3DAnchor       ((TYP_FAC_annC << 16) | 0x8)

#endif
