/* -*- mode: c++ -*- */
#ifndef dgbCEnums_h
#define dgbCEnums_h

enum dgbCHighlightMethodEnm 
{
    dgbC_HIGHLIGHT_NONE = 0,
    dgbC_STRESS_LINE,
    dgbC_PART_INSTANCES,
    dgbC_DISPLAY_GRPS,
    dgbC_NODE_SETS,
    dgbC_ELEMENT_SETS,
    dgbC_SURFACE_SETS,
    dgbC_NODE_LABELS,
    dgbC_ELEMENT_LABELS,
    dgbC_SETS,
    dgbC_PICKED_ITEMS,
    dgbC_PICKED_ELEMS,
    dgbC_PICKED_NODES,
    dgbC_PICKED_CELLS,
    dgbC_PICKED_FACES,
    dgbC_PICKED_EDGES,
    dgbC_PICKED_WIRES,
    dgbC_PICKED_REFPTS,
    dgbC_MATERIALS,
    dgbC_SECTIONS,
    dgbC_LAYUPS,
    dgbC_PLIES,
    dgbC_ELEMENT_TYPES,
    dgbC_AVERAGE_REGIONS,
    dgbC_PICKED_DATUMS,
    dgbC_NAMED_DATUMS,
    dgbC_ODB_CSYS,
    dgbC_USER_CSYS,
    dgbC_PICKED_INSTANCES
};

enum dgbCSelectTypeEnm 
{
    dgbC_SELECT_NONE = 0,
    dgbC_SELECT_ALL_MODEL,
    dgbC_SELECT_PART_INSTANCES,
    dgbC_SELECT_ALL_ELEMENTS,
    dgbC_SELECT_ELEMENT_SETS,
    dgbC_SELECT_ELEMENT_LABELS,
    dgbC_SELECT_ELEMENT_PICK,
    dgbC_SELECT_ALL_NODES,
    dgbC_SELECT_NODE_SETS,
    dgbC_SELECT_NODE_LABELS,
    dgbC_SELECT_NODE_PICK,
    dgbC_SELECT_ALL_SURFACES,
    dgbC_SELECT_SURFACE_SETS,
    dgbC_SELECT_CELLS,
    dgbC_SELECT_FACES,
    dgbC_SELECT_EDGES,
    dgbC_SELECT_WIRES,
    dgbC_SELECT_REFPTS,
    dgbC_SELECT_MATERIALS,
    dgbC_SELECT_SECTIONS,
    dgbC_SELECT_LAYUPS,
    dgbC_SELECT_PLIES,
    dgbC_SELECT_ELTYPES,
    dgbC_SELECT_DATUMS,
    dgbC_SELECT_ODB_CSYS,
    dgbC_SELECT_USER_CSYS,
    dgbC_SELECT_ATTACHMENTS
};

#endif // #ifndef dgbC_Enums_h
