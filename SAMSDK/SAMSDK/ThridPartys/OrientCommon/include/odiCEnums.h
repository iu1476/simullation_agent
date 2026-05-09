#ifndef odiCEnums_h
#define odiCEnums_h

// Begin local includes

//
// SECTION: Enumerations
//

enum calCPartInstanceTypeEnm
{
    calC_USER_DEFINED,
    calC_CYCLIC_SECTOR
};

enum calCVectorRangeTypeEnum
{
    res_VECTOR_RANGE_NOT_SET = 0,
    res_VECTOR_RANGE_MAG,                 // Compute range for vector mag.
    res_VECTOR_RANGE_EACH_COMP,           // Compute range for each component.
    res_VECTOR_RANGE_MAG_AND_EACH_COMP    // Compute range for mag. and each component.
};

enum calCVariableRefinementTypeEnm
{
    calC_NO_REFINEMENT,
    calC_INVARIANT,
    calC_COMPONENT
};

enum calCDisplaySurfaceEnm
{
    calC_BOTH_SURFACES,
    calC_TOP_SURFACE,
    calC_BOTTOM_SURFACE
};

enum calCLabelStyleEnm
{
    calC_LABEL_ARABIC_UPPER,
    calC_LABEL_ARABIC_LOWER,
    calC_LABEL_ARABIC_NUMBER,
    calC_LABEL_ROMAN_UPPER,
    calC_LABEL_ROMAN_LOWER,
    calC_LABEL_FILLED_CIRCLE,
    calC_LABEL_FILLED_SQUARE,
    calC_LABEL_FILLED_DIAMOND,
    calC_LABEL_FILLED_TRIANGLE,
    calC_LABEL_HOLLOW_CIRCLE,
    calC_LABEL_HOLLOW_SQUARE,
    calC_LABEL_HOLLOW_DIAMOND,
    calC_LABEL_HOLLOW_TRIANGLE,
    calC_LABEL_PLUS,
    calC_LABEL_CROSS
};

enum calCMarkerSizeEnm
{
    calC_SMALL_MARKER,
    calC_MEDIUM_MARKER,
    calC_LARGE_MARKER
};

enum calCMarkerTypeEnm
{
    calC_FILLED_CIRCLE_MARKER,
    calC_FILLED_SQUARE_MARKER,
    calC_FILLED_DIAMOND_MARKER,
    calC_FILLED_TRIANGLE_MARKER,
    calC_HOLLOW_CIRCLE_MARKER,
    calC_HOLLOW_SQUARE_MARKER,
    calC_HOLLOW_DIAMOND_MARKER,
    calC_HOLLOW_TRIANGLE_MARKER,
    calC_PLUS_MARKER,
    calC_CROSS_MARKER
};

enum calCLineThicknessEnm
{
    calC_THIN_LINE,
    calC_MEDIUM_LINE,
    calC_THICK_LINE
};

enum calCLineStyleEnm
{
    calC_SOLID_LINE,
    calC_DASHED_LINE,
    calC_DOTTED_LINE,
    calC_DASH_DOT_LINE
};

enum calCPresetColorEnm
{
    calC_BLACK,
    calC_RED,
    calC_GREEN,
    calC_BLUE,
    calC_CYAN,
    calC_MAGENTA,
    calC_YELLOW,
    calC_WHITE,
    calC_GREY10,
    calC_GREY20,
    calC_GREY30,
    calC_GREY40,
    calC_GREY50,
    calC_GREY60,
    calC_GREY70,
    calC_GREY80,
    calC_GREY90
};

enum calCArrowHeadStyleEnm
{
    calC_FILLED_ARROWHEAD,
    calC_HOLLOW_ARROWHEAD,
    calC_NO_ARROWHEAD
};

enum calCColorMethodEnm
{
    calC_UNIFORM_COLOR,
    calC_SPECTRUM_COLOR,
    calC_COMPONENT_COLOR
};

enum calCSymmetryTypeEnm
{
    calC_NONE_SYMMETRY,
    calC_CYCLIC_SYMMETRY,
    calC_HALF_SYMMETRY,
    calC_QUARTER_SYMMETRY
};

enum odiCTransformTypeEnm
{
    odiC_TRANSFORM_ASIS,
    odiC_TRANSFORM_NODALSYS,
    odiC_TRANSFORM_USERSYS,
    odiC_TRANSFORM_ANGULAR
};

#endif /* odiCEnums_h */