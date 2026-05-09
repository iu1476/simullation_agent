/*   -*- mode: c++ -*-   */
#ifndef gmlTypeTable_h
#define gmlTypeTable_h

// Begin local includes

#include <typArchitecture.h>
#include <typTypeTables.h>
#include <gmlFacilityTag.h>

#define TYP_TIX_gmlGeometricModel	 ((TYP_FAC_gml << 16) | 0x0001)
#define TYP_TIX_gmlSolid        	 ((TYP_FAC_gml << 16) | 0x0002)
#define TYP_TIX_gmlShellGeometry	 ((TYP_FAC_gml << 16) | 0x0003)
#define TYP_TIX_gmlWireframe   	 ((TYP_FAC_gml << 16) | 0x0004)
#define TYP_TIX_gmlSweepPath    	 ((TYP_FAC_gml << 16) | 0x0005)
#define TYP_TIX_gmlListComponent        ((TYP_FAC_gml << 16) | 0x0006)
#define TYP_TIX_gmlGeometricComponent   ((TYP_FAC_gml << 16) | 0x0007)
#define TYP_TIX_gmlCellGI               ((TYP_FAC_gml << 16) | 0x0008)
#define TYP_TIX_gmlCoedgeGI             ((TYP_FAC_gml << 16) | 0x0009)
#define TYP_TIX_gmlFaceGI               ((TYP_FAC_gml << 16) | 0x000A)
#define TYP_TIX_gmlVertexGI             ((TYP_FAC_gml << 16) | 0x000B)
#define TYP_TIX_gmlGMTable              ((TYP_FAC_gml << 16) | 0x000C)
#define TYP_TIX_gmlBaseSketch           ((TYP_FAC_gml << 16) | 0x000D)
#define TYP_TIX_gmlSketchRepository     ((TYP_FAC_gml << 16) | 0x000E)
#define TYP_TIX_gmlSketchWrapper        ((TYP_FAC_gml << 16) | 0x000F)
#define TYP_TIX_gmlGMAdo                ((TYP_FAC_gml << 16) | 0x0010)
#define TYP_TIX_gmlBaseSketchAdo        ((TYP_FAC_gml << 16) | 0x0011)
#define TYP_TIX_gmlBasePlacement        ((TYP_FAC_gml << 16) | 0x0012)
#define TYP_TIX_gmlBaseSketchArray	 ((TYP_FAC_gml << 16) | 0x0013)

extern typArchCompEntry gmlArchEntry();

#endif
