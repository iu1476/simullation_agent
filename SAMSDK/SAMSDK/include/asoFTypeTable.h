/*   -*- mode: c++ -*-   */
#ifndef asoFTypeTable_h
#define asoFTypeTable_h

// Begin local includes

#include <typTypeTables.h>
#include <typArchitecture.h>
#include <asoFFacilityTag.h>
#include <ftrTypeTable.h>


#define TYP_TIX_asoFInstance                ((TYP_FAC_asoF << 16) | 0x0001)
#define TYP_TIX_asoFFeature                 ((TYP_FAC_asoF << 16) | 0x0002)
#define TYP_TIX_asoFPartInstance            ((TYP_FAC_asoF << 16) | 0x0003)
#define TYP_TIX_asoFPosition	             ((TYP_FAC_asoF << 16) | 0x0004)
#define TYP_TIX_asoFEdgeEdge	             ((TYP_FAC_asoF << 16) | 0x0005)
#define TYP_TIX_asoFFaceFace	             ((TYP_FAC_asoF << 16) | 0x0006)
#define TYP_TIX_asoFContactGeom             ((TYP_FAC_asoF << 16) | 0x0007)
#define TYP_TIX_asoFCollector               ((TYP_FAC_asoF << 16) | 0x0008)
#define TYP_TIX_asoFParallelCsys            ((TYP_FAC_asoF << 16) | 0x0009)
#define TYP_TIX_asoFCoincidentPoint         ((TYP_FAC_asoF << 16) | 0x000A)
#define TYP_TIX_asoFTransformData           ((TYP_FAC_asoF << 16) | 0x000B)
#define TYP_TIX_asoFTransformDataArray      ((TYP_FAC_asoF << 16) | 0x000C)
#define TYP_TIX_asoFArrayTransformDataArray ((TYP_FAC_asoF << 16) | 0x000D)
#define TYP_TIX_asoFBoolean                 ((TYP_FAC_asoF << 16) | 0x000E)
#define TYP_TIX_asoFMerge                   ((TYP_FAC_asoF << 16) | 0x000F)
#define TYP_TIX_asoFCut                     ((TYP_FAC_asoF << 16) | 0x0010)


extern typArchCompEntry asoFArchEntry();

#endif
