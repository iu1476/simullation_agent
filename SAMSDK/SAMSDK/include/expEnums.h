/* -*- mode: c++ -*- */
#ifndef expEnums_h
#define expEnums_h


enum expLeafEnm
{
    exp_EMPTY_LEAF,
    exp_DEFAULT_MODEL,
    exp_ALL_ELEMENTS,
    exp_ALL_NODES,
    exp_ALL_SURFACES,
    exp_ALL_GEOMETRY,
    exp_ALL_DATUMS
};

enum expDgTypeEnm 
{
    exp_DGTYPE_NONE = 0,
    exp_DGTYPE_PART,
    exp_DGTYPE_ASSEMBLY,
    exp_DGTYPE_PART_ASSEMBLY,
    exp_DGTYPE_ODB,
    exp_DGTYPE_ALL
};

enum expActionEnm 
{
    exp_ACTION_NONE = 0,
    exp_ACTION_REPLACE,
    exp_ACTION_ADD,
    exp_ACTION_REMOVE,
    exp_ACTION_INTERSECTION,
    exp_ACTION_EITHER,
    exp_ACTION_NEGATE,
    exp_ACTION_UNDOLAST,
    exp_ACTION_REDOLAST
};

#endif // #ifndef expEnums_h
