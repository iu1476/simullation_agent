
#ifndef korCOutputTypes_h
#define korCOutputTypes_h

// Begin local includes
// End local includes

// Stolen from enum odb_ResultPositionEnum: 

enum LocationEnm {
	UNDEFINED,
	NODAL,
	ELEMENT_NODAL,
	MTL_POINT,
	INT_POINT,
	CENTROID,
	ELEMENT_FACE,
	WHOLE_ELEMENT,
	WHOLE_REGION,
	WHOLE_PART_INSTANCE,
	WHOLE_MODEL,
	GENERAL_PARTICLE,
	NUM_OUTPUT_POSITION,
	SURFACE,
	SURFACE_NODAL,
	MTL_POINT_MAX
};

enum OutputTypeEnm
{
	SCALAR,
	VECTOR,
	TENSOR,
	MAGDIR,
	TWOVECTOR,
	TWOTENSOR,
	QUATERNION,
	NORMAL
};

#endif // !defined korC_OutputTypes_h