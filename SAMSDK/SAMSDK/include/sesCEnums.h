/* -*- mode: c++ -*- */
#ifndef sesCEnums_h
#define sesCEnums_h

enum sesCAttribColorMapTypeEnm
{
    sesC_MATERIAL_MAP,
    sesC_SECTION_MAP,
    sesC_LAYUP_MAP,
    sesC_PLY_MAP,
    sesC_PART_MAP,
    sesC_INSTANCE_MAP,
    sesC_NSET_MAP,
    sesC_ELSET_MAP,
    sesC_ELTYPE_MAP,
    sesC_AVERAGING_REGION_MAP,
    sesC_PLOT_MAP,    // Visualization module defaults
    sesC_ASSEMBLY_MAP, // Assembly module defaults
    sesC_PROPERTY_MAP, // Property module defaults
    sesC_SET_MAP,
    sesC_SURF_MAP,
    sesC_SKIN_MAP,
    sesC_STRINGER_MAP,
    sesC_PROFILE_MAP,
    sesC_PART_SHAPE_MAP,
    sesC_PART_STATUS_MAP,
    sesC_PART_GEOM_MAP,  //Part module defaults
    sesC_MESH_MAP,
    sesC_INSTANCE_TYPE_MAP,
    sesC_LOAD_MAP,
    sesC_BC_MAP,
    sesC_INTERACTION_MAP,
    sesC_CONSTRAINT_MAP,
    sesC_INTERACTION_TYPE_MAP,
    sesC_INTERACTION_PROP_MAP,
    sesC_CONSTRAINT_TYPE_MAP,
    sesC_CONNECTOR_MAP,
    sesC_CONNECTOR_TYPE_MAP,
    sesC_DISPLAY_GRP_MAP,
    sesC_SELECTION_GRP_MAP,
    sesC_CONNECTOR_PROP_MAP,
    sesC_INTERNAL_SET_MAP,
    sesC_INTERNAL_SURF_MAP,
	sesC_PLATE_MAP   
};

enum sesCColorModeEnm
{
    sesC_DEFAULT_COLORS,
    sesC_LEAF_COLORS,
    sesC_PART_MAP_COLORS,
    sesC_INSTANCE_MAP_COLORS,
    sesC_MATERIAL_MAP_COLORS,
    sesC_ELSET_MAP_COLORS,
    sesC_ELTYPE_MAP_COLORS,
    sesC_SECTION_MAP_COLORS,
    sesC_LAYUP_MAP_COLORS,
    sesC_PLY_MAP_COLORS,
    sesC_AVERAGING_REGION_MAP_COLORS,
    sesC_PLOT_MAP_COLORS,
    sesC_ASSEMBLY_MAP_COLORS,
    sesC_PROPERTY_MAP_COLORS,
    sesC_SET_MAP_COLORS,
    sesC_SURF_MAP_COLORS,
    sesC_SKIN_MAP_COLORS,
    sesC_STRINGER_MAP_COLORS,
    sesC_PROFILE_MAP_COLORS,
    sesC_PART_SHAPE_MAP_COLORS,
    sesC_PART_STATUS_MAP_COLORS,
    sesC_PART_GEOM_MAP_COLORS,
    sesC_MESH_MAP_COLORS,
    sesC_INSTANCE_TYPE_MAP_COLORS,
    sesC_LOAD_MAP_COLORS,
    sesC_BC_MAP_COLORS,
    sesC_INTERACTION_MAP_COLORS,
    sesC_CONSTRAINT_MAP_COLORS,
    sesC_INTERACTION_TYPE_MAP_COLORS,
    sesC_INTERACTION_PROP_MAP_COLORS,
    sesC_CONSTRAINT_TYPE_MAP_COLORS,
    sesC_CONNECTOR_MAP_COLORS,
    sesC_CONNECTOR_TYPE_MAP_COLORS,
    sesC_CONNECTOR_PROP_MAP_COLORS,
    sesC_DISPLAY_GRP_MAP_COLORS,
    sesC_SELECTION_GRP_MAP_COLORS,
    sesC_INTERNAL_SET_MAP_COLORS,
    sesC_INTERNAL_SURF_MAP_COLORS,
    sesC_PLATE_MAP_COLORS,
    sesC_UNASSIGNED_COLOR
};

enum sesCCutTypeEnm
{
    sesC_NO_CUT = 0,
    sesC_CUT_PLANE,
    sesC_CUT_CYLINDER,
    sesC_CUT_SPHERE
};

enum sesCCutAxisEnm {
    sesC_CUT_AXIS_0 = 0,
    sesC_CUT_AXIS_1,
    sesC_CUT_AXIS_2
};

enum sesCCutMotionTypeEnm
{
    sesC_TRANSLATE = 0,
    sesC_ROTATE
};

enum sesCCutModeEnm
{
    sesC_CUTNONE = 0,
    sesC_CUTABOVE = 1,
    sesC_CUTBELOW = 2,
    sesC_CUTCAP = 4,
    sesC_CUTABOVE_CAP = 5,
    sesC_CUTBELOW_CAP = 6,
    sesC_CUTALL = 7
};

#endif //sesC_Enums_h