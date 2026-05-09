/*   -*- mode: c++ -*-   */
#ifndef rgnFTypeTable_h
#define rgnFTypeTable_h

// Begin local includes
#include <typTypeTables.h>
#include <typArchitecture.h>
#include <rgnFFacilityTag.h>

#define TYP_TIX_rgnFSet         	((TYP_FAC_rgnF << 16) | 0x0001)
#define TYP_TIX_rgnFSidedSet         	((TYP_FAC_rgnF << 16) | 0x0002)
#define TYP_TIX_rgnFProperty         	((TYP_FAC_rgnF << 16) | 0x0003)
#define TYP_TIX_rgnFMyProperty         ((TYP_FAC_rgnF << 16) | 0x0004) // @
#define TYP_TIX_rgnFGeomSet         	((TYP_FAC_rgnF << 16) | 0x0005) 
#define TYP_TIX_rgnFMeshSet         	((TYP_FAC_rgnF << 16) | 0x0006) 
#define TYP_TIX_rgnFMeshProperty      	((TYP_FAC_rgnF << 16) | 0x0007) 
#define TYP_TIX_rgnFElemTypeProp      	((TYP_FAC_rgnF << 16) | 0x0008) 
#define TYP_TIX_rgnFMeshStyleProp      ((TYP_FAC_rgnF << 16) | 0x0009) 
#define TYP_TIX_rgnFEdgeSeedProp       ((TYP_FAC_rgnF << 16) | 0x000A) 
#define TYP_TIX_rgnFMapRegionProp      ((TYP_FAC_rgnF << 16) | 0x000B) 
#define TYP_TIX_rgnFSweepRevRegionProp ((TYP_FAC_rgnF << 16) | 0x000C) 
#define TYP_TIX_rgnFMeshSidedSet       ((TYP_FAC_rgnF << 16) | 0x000D)
#define TYP_TIX_rgnFPartProperty       ((TYP_FAC_rgnF << 16) | 0x000E)
#define TYP_TIX_rgnFPartSeedProp       ((TYP_FAC_rgnF << 16) | 0x000F)
#define TYP_TIX_rgnFDelPartSeedProp    ((TYP_FAC_rgnF << 16) | 0x0010)
#define TYP_TIX_rgnFDelEdgeSeedProp    ((TYP_FAC_rgnF << 16) | 0x0011)
#define TYP_TIX_rgnFElemGeomSenseProp  ((TYP_FAC_rgnF << 16) | 0x0012)
#define TYP_TIX_rgnFSeamCrackCreateProp ((TYP_FAC_rgnF << 16) | 0x0013)
#define TYP_TIX_rgnFSeamCrackDelProp   ((TYP_FAC_rgnF << 16) | 0x0014)
#define TYP_TIX_rgnFGeomThicknessProp  ((TYP_FAC_rgnF << 16) | 0x0015)
#define TYP_TIX_rgnFStackDirProp  ((TYP_FAC_rgnF << 16) | 0x0016)
#define TYP_TIX_rgnFMeshSetData  ((TYP_FAC_rgnF << 16) | 0x0017)
#define TYP_TIX_rgnFMeshSidedSetData  ((TYP_FAC_rgnF << 16) | 0x0018)
#define TYP_TIX_rgnFMeshSubset  ((TYP_FAC_rgnF << 16) | 0x0019)
#define TYP_TIX_rgnFMeshBVSubset  ((TYP_FAC_rgnF << 16) | 0x001A)
#define TYP_TIX_rgnFMeshUnsortedSubset  ((TYP_FAC_rgnF << 16) | 0x001B)
#define TYP_TIX_rgnFMeshSubsetArray  ((TYP_FAC_rgnF << 16) | 0x001C)
#define TYP_TIX_rgnFBLCtrlsProp  ((TYP_FAC_rgnF << 16) | 0x001D)

extern typArchCompEntry rgnFArchEntry();

#endif
