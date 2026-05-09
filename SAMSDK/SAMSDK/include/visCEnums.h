/*   -*- mode: c++ -*-   */
#ifndef visCEnums_h
#define visCEnums_h

// Begin local includes

#define visC_SPECTRUM_RAINBOW_str             "Rainbow"
#define visC_SPECTRUM_REVERSED_RAINBOW_str    "Reversed rainbow"
#define visC_SPECTRUM_BLACK_TO_WHITE_str      "Black to white"
#define visC_SPECTRUM_WHITE_TO_BLACK_str      "White to black"
#define visC_SPECTRUM_RED_TO_BLUE_str         "Red to blue"
#define visC_SPECTRUM_BLUE_TO_RED_str         "Blue to red"
#define visC_SPECTRUM_WRAP_AROUND_str         "Wrap around"

enum visCContourSpectrumEnm
{
    visC_SPECTRUM_RAINBOW,
    visC_SPECTRUM_REVERSED_RAINBOW,
    visC_SPECTRUM_BLACK_TO_WHITE,
    visC_SPECTRUM_WHITE_TO_BLACK,
    visC_SPECTRUM_RED_TO_BLUE,
    visC_SPECTRUM_BLUE_TO_RED,
    visC_SPECTRUM_WRAP_AROUND,
    visC_SPECTRUM_USER_DEFINED
};

enum visCContourOutsideLimitsModeEnm
{
    visC_OUTSIDE_LIMITS_MODE_SPECTRUM,
    visC_OUTSIDE_LIMITS_MODE_SPECIFY
};


enum visCContourAnimLimitsEnm
{
    visC_ANIM_LIMIT_FIRST_LAST,
    visC_ANIM_LIMIT_CURRENT,
    visC_ANIM_LIMIT_STUPID,
    visC_ANIM_LIMIT_ALL_FRAMES
};

enum visCContourStyleEnm
{
    visC_CONTOUR_LINE,
    visC_CONTOUR_BANDED,
    visC_CONTOUR_QUILT,
    visC_CONTOUR_ISOSURFACE
};

enum visCTensorDisplayQuantityEnm
{
    visC_TENSOR_DISPLAY_ALL_PRIN = 0,
    visC_TENSOR_DISPLAY_SELECTED,
    visC_TENSOR_DISPLAY_ALL_DIRECT,
    visC_TENSOR_DISPLAY_ALL_SHEAR,
    visC_TENSOR_DISPLAY_SELECTED_DIRECT,
    // DNOTE: All new enums must be added above this line
    visC_MaxTensorDisplayQuantity
};

enum visCTensorDisplayPositionEnm
{
    visC_TENSOR_DISPLAY_INT_PT,
    visC_TENSOR_DISPLAY_CENTROID,
    visC_TENSOR_DISPLAY_NODAL
};

enum visCPathPlotLabelEnm
{
    visC_SEQ_ID,
    visC_TRUE_DIST,
    visC_NORM_DIST,
    visC_TRUE_DIST_X,
    visC_TRUE_DIST_Y,
    visC_TRUE_DIST_Z
};

enum visCPathPlotExtractMthdEnm
{
    visC_CONTROL_POINTS,
    visC_INTERSECTIONS
};


enum visCVariableTypeEnum
{
    visC_PRIMARY,
    visC_SYMBOL,
    visC_DEFORMED,
    visC_STATUS,
    visC_FIELD_DATA
};

enum visCNotFoundItemEnum
{
    visC_PART_NOT_FOUND,
    visC_PATH_NOT_FOUND,
    visC_MODEL_NOT_FOUND,
    visC_FIELDMODEL_NOT_FOUND,
    visC_SECTIONDESC_NOT_FOUND,
    visC_SCENESTATE_NOT_FOUND,
    visC_SCENECONTROL_NOT_FOUND,
    visC_CURVP_NOT_FOUND
};

#endif /* visCEnums_h */