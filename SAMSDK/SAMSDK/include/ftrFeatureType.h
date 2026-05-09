/* -*- mode: c++ -*- */
#ifndef ftrFeatureType_h
#define ftrFeatureType_h


//ONLY APPEND TO THE LIST!!!!
//DO NOT REMOVE OR INSERT

// ftrFeature types
enum ftrFeatureType {
        // part geometry feature types
    ftr_EXTRUDE =0,
    ftr_REVOLVE =1,
    ftr_SWEEP =2,
    ftr_FLAT_EXTRUDE =3 ,              // flat extrude == planar shell
    ftr_FLAT_SHELL_EXTRUDE = 4,        // flat shell == planar wire
    ftr_FLAT_EXTRUDE_AXIAL = 5,        // same but requires a centerline
    ftr_FLAT_SHELL_EXTRUDE_AXIAL=6,  // same but requires a centerline
    ftr_FLAT_PROTRUSION_EXTRUDE =7,
    ftr_FLAT_SHELL_PROTRUSION_EXTRUDE=8,
    ftr_FLAT_WIRE = 9,
    ftr_PROTRUSION_EXTRUDE =10,
    ftr_PROTRUSION_REVOLVE =11,
    ftr_PROTRUSION_SWEEP =12,
    ftr_CUT_EXTRUDE =13,
    ftr_CUT_EXTRUDE_THRU_ALL =14,
    ftr_CUT_REVOLVE =15,
    ftr_CUT_SWEEP =16,
    ftr_SHELL_EXTRUDE =17,
    ftr_SHELL_SWEEP =18,
    ftr_SHELL_REVOLVE =19,
    ftr_SHELL_PROTRUSION_EXTRUDE=20,
    ftr_SHELL_PROTRUSION_REVOLVE=21,
    ftr_SHELL_PROTRUSION_SWEEP=22,
    ftr_WIRE_DOTS =23,

    ftr_BLANK = 24,
    ftr_BLEND_ROUND =25,
    ftr_HOLE_BLIND=26,
    ftr_HOLE_THRU_ALL=27,
    ftr_REMOVE_FACES=28,
    // datum types
    ftr_DATUM_POINT=29,
    ftr_DATUM_AXIS =30,
    ftr_DATUM_PLANE=31,
    ftr_DATUM_CSYS =32,

    // partition types
    ftr_SP_CELL_PLN_PT_NORMAL =33,
    ftr_SP_CELL_PLN_3_PTS =34,
    ftr_SP_CELL_PLN_EDGE_PT =35,
    ftr_SP_CELL_PLN_DTM_PLN =36,
    ftr_SP_CELL_PATCH_N_PTS =37,
    ftr_SP_CELL_PATCH_N_EDGES =38,
    ftr_SP_CELL_EXTENDED_FACE =39,
    ftr_SP_CELL_SWEEP_EDGES =40,
    ftr_SP_FACE_BY_LINE =41,
    ftr_SP_FACE_BY_CURVE =42,
    ftr_SP_FACE_EXTENDED_FACE =43,
    ftr_SP_FACE_INTERSECT =44,
    ftr_SP_FACE_SKETCH =45,
    ftr_SP_EDGE =46,

    // part analytical rigid surface types
    ftr_ANALYTIC_RIGID_SURFACE_CYLINDER=47,
    ftr_ANALYTIC_RIGID_SURFACE_REVOLUTION =48,
    ftr_ANALYTIC_RIGID_SURFACE_SEGMENT =49,
    ftr_ANALYTIC_RIGID_SURFACE_SEGMENT_AXIAL=50,

    // specials for rigid body
    ftr_RIGID_BODY_NODE =51,

    // other feature types
    ftr_REGION =52,
    ftr_ORPHAN_MESH=53,
    ftr_AUTO_SPLIT_FACES=54,
    ftr_INSTANCE =55,
    ftr_COLLECTOR =56,

    // position
    ftr_POSITION =57,

    // newly added features
    ftr_SHELL_CUT_REVOLVE=58,
    ftr_SP_FACE_PLN_DTM_PLN=59,
    ftr_PROTRUSION_EXTRUDE_TO_SURFACE=60,
    ftr_CUT_EXTRUDE_TO_SURFACE =61,
    ftr_SHELL_PROTRUSION_EXTRUDE_TO_SURFACE =62,
    ftr_BLEND_CHAMFER =63,
    ftr_REMOVE_EDGES =64,
    ftr_REMOVE_VERTICES =65,
    ftr_REMOVE_CELLS =66,
    ftr_ADD_FACES =67,
    ftr_BLANK_COMPRESSED=68,
    ftr_REMOVE_FACES_AND_STITCH=69,
    ftr_LOFT =70,
    ftr_PROTRUSION_LOFT = 71,
    ftr_CUT_LOFT =72,
    ftr_SHELL_LOFT = 73,
    ftr_SHELL_PROTRUSION_LOFT = 74,
    ftr_SPLINE_DOTS =75,
    ftr_POLYLINE_DOTS =76,
    ftr_DASSEMBLY =77,
    ftr_SP_EDGE_PARAMETER =78,
    ftr_SP_EDGE_POINT =79,
    ftr_SP_EDGE_DTM_PLN =80,
    ftr_SP_CELL_SKETCH =81,
    ftr_REMOVE_SLIVERS =82,
    ftr_REMOVE_SMALL_FACES =83,
    ftr_REMOVE_SMALL_EDGES =84,
    ftr_MERGE_EDGES =85,

    // Virtual topology feature - needed for cached regen
    ftr_VIRTUAL_TOPOLOGY =86,

    ftr_REMOVE_WIRE_EDGES =87,

    // Assembly boolean features
    ftr_ASM_MERGE =88,
    ftr_ASM_CUT =89,

    //more repairfeatures
    ftr_CONVERT_TO_ANALYTICAL=90,
    ftr_CONVERT_TO_PRECISE=91,
    ftr_REMOVE_REDUNDANT_ENTITIES=92,
    ftr_REPLACE_FACES=93,
    ftr_STITCH=94,

    ftr_AUTO_VIRTUAL_TOPOLOGY =95,

    // Fastener feaures
    ftr_ATTACHMENT_DOTS =96,
    ftr_ATTACHMENT_LINES =97,
    ftr_RESTORE_VIRTUAL_TOPOLOGY =98,

    ftr_WIRE_ROUND =99, // fillet between 2 wires

    ftr_REMOVE_ATTACHMENTS = 100, //attachments
    ftr_AUTO_REPAIR = 101,

    ftr_OFFSET_FACES = 102,
    ftr_EXTEND_FACES = 103,
    ftr_BLEND_FACES = 104,

    ftr_RECTANGLE_MESH = 105,
    ftr_CYLINDER_MESH = 106,
    ftr_SPHERE_MESH = 107,
    ftr_STIFFENEDPLATE_MESH = 108,
    ftr_CHIEF_MESH = 109,
    ftr_NODE_MESH = 110,
    ftr_ELEMENT_MESH = 111,
    ftr_CUBOID_MESH = 112,
    ftr_PLATE_WITH_HOLE_MESH = 113,
    // if you append to this list, please update GetDescription()
};
#endif
