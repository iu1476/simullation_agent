/*   -*- mode: c++ -*-   */
#ifndef mshTypeTable_h
#define mshTypeTable_h

// Begin local includes

#include <typTypeTables.h>
#include <typArchitecture.h>
#include <mshFacilityTag.h>


#define TYP_TIX_mshDiscreteEntity	((TYP_FAC_msh << 16) | 0x0001)
#define TYP_TIX_mshDiscreteVertex	((TYP_FAC_msh << 16) | 0x0002)
#define TYP_TIX_mshDiscreteCoedge	((TYP_FAC_msh << 16) | 0x0003)
#define TYP_TIX_mshDiscreteFace	((TYP_FAC_msh << 16) | 0x0004)
#define TYP_TIX_mshDiscreteEntityArray	((TYP_FAC_msh << 16) | 0x0005)
#define TYP_TIX_mshDiscreteVertexArray	((TYP_FAC_msh << 16) | 0x0006)
#define TYP_TIX_mshDiscreteCoedgeArray	((TYP_FAC_msh << 16) | 0x0007)
#define TYP_TIX_mshDiscreteFaceArray	((TYP_FAC_msh << 16) | 0x0008)
#define TYP_TIX_mshMesh		((TYP_FAC_msh << 16) | 0x0009)
#define TYP_TIX_mshMesh0D		((TYP_FAC_msh << 16) | 0x000A)
#define TYP_TIX_mshMesh1D		((TYP_FAC_msh << 16) | 0x000B)
#define TYP_TIX_mshMesh2D		((TYP_FAC_msh << 16) | 0x000C)
#define TYP_TIX_mshMesh3D		((TYP_FAC_msh << 16) | 0x000D)
#define TYP_TIX_mshNode                ((TYP_FAC_msh << 16) | 0x000E)
#define TYP_TIX_mshNodeData            ((TYP_FAC_msh << 16) | 0x000F)
#define TYP_TIX_mshDiscreteCell        ((TYP_FAC_msh << 16) | 0x0010)
#define TYP_TIX_mshDiscreteCellArray   ((TYP_FAC_msh << 16) | 0x0011)
#define TYP_TIX_mshInterface           ((TYP_FAC_msh << 16) | 0x0012)
#define TYP_TIX_mshInterfaceList       ((TYP_FAC_msh << 16) | 0x0013)
#define TYP_TIX_mshReinforcement       ((TYP_FAC_msh << 16) | 0x0014)

extern typArchCompEntry mshArchEntry();

#endif
