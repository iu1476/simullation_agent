// gdy_Types.h

#ifndef gdyTypes_h
#define gdyTypes_h

// Begin local includes
#include <omuPrimEnum.h>

enum gdyHitRecType {
    gdy_Geometry = 1000,
    gdy_Datum,
    gdy_Mesh,
    gdy_Feature,
    gdy_IP,
    gdy_RefPoint,
    gdy_Annotation,
    gdy_MeshSet,
    gdy_Attribute,
    gdy_None
};

enum gdyCsysAxisType {
    gdy_Csys_Axis_Invalid,
    gdy_Csys_Axis1,
    gdy_Csys_Axis2,
    gdy_Csys_Axis3
};

enum gdyReinfType {
    gdy_Reinf_None = 20,
    gdy_Reinf_Skin,
    gdy_Reinf_Stringer
};

typedef omuPrimEnum<gdyCsysAxisType,1> gdyCsysAxisTypeConst;
// Surface type qualifier
enum gdySurfType {
    gdy_SURF_1 = 100,
    gdy_SURF_2,
    gdy_SURF_3,
    gdy_SURF_4,
    gdy_SURF_5,
    gdy_SURF_6,
    gdy_POS_SURF,          // Along positive normal
    gdy_NEG_SURF,          // Along negative normal
    gdy_END1_SURF,         // End 1
    gdy_END2_SURF,         // End 2
    gdy_CIRCUM_SURF,       // Circumferencial
    gdy_DOUBLESIDED_SURF,  // Double-sided, i.e. both POS & NEG sides
    gdy_EDGE_1,
    gdy_EDGE_2,
    gdy_EDGE_3,
    gdy_EDGE_4,
    gdy_INVALID_SURF       // Invalid
};

enum gdyBoundingRegionType {
	gdy_BoxRegion,
	gdy_CylinderRegion,
	gdy_SphereRegion
	
};

#endif  // #ifdef  gdy_Types_h
