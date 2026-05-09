#ifndef fbdCEnums_h
#define fbdCEnums_h

//
// SECTION: Enums
//

enum fbdCSummationLocationEnm
{
	fbdC_CENTROID,
	fbdC_SPECIFY
};

enum fbdCComponentResolutionEnm
{
	fbdC_NORMAL_TANGENTIAL,
	fbdC_CSYS
};

enum fbdCCreateMethodEnm
{
	fbdC_ELEM_PICK_NODE_PICK,
	fbdC_ELEM_PICK_NODE_LABEL,
	fbdC_ELEM_PICK_NODE_DG,
	fbdC_ELEM_PICK_NODE_SET,
	fbdC_ELEM_LABEL_NODE_PICK,
	fbdC_ELEM_LABEL_NODE_LABEL,
	fbdC_ELEM_LABEL_NODE_DG,
	fbdC_ELEM_LABEL_NODE_SET,
	fbdC_ELEM_DG_NODE_PICK,
	fbdC_ELEM_DG_NODE_LABEL,
	fbdC_ELEM_DG_NODE_DG,
	fbdC_ELEM_DG_NODE_SET,
	fbdC_ELEM_SET_NODE_PICK,
	fbdC_ELEM_SET_NODE_LABEL,
	fbdC_ELEM_SET_NODE_DG,
	fbdC_ELEM_SET_NODE_SET,
	fbdC_SURFACE_SET,
	fbdC_SURFACE_PICK,
	fbdC_EDGE_PICK,
	fbdC_SURFACE_DG
};

#endif // fbdCEnums_h