/*   -*- mode: c++ -*-   */
#ifndef odpCEnums_h
#define odpCEnums_h
#include <omuPrimEnum.h>  //WYF ADD
// Begin local includes

enum odpCExtrapAlgorithmEnm
{
    odpC_COMPUTE_EXTRAP_AVERAGE,
    odpC_EXTRAP_COMPUTE_AVERAGE,
    odpC_EXTRAP_AVERAGE_COMPUTE
};

enum odpCQuantityToPlotEnm
{
    odpC_FIELD_OUTPUT,
    odpC_DISCONTINUITIES
};

enum odpCSectorSelectionTypeEnm
{
    odpC_SELECT_BY_NUMBER = 1,
    odpC_SELECT_BY_ANGLE,
    odpC_SELECT_ALL
};

enum odpCOldPlotModeEnm
{
    odpC_NO_MODE_DEP = 0,
    odpC_FAST_DEP,
    odpC_UNDEFORMED_SHAPE_DEP,
    odpC_DEFORMED_SHAPE_DEP,
    odpC_CONTOUR_DEP,
    odpC_SYMBOL_DEP,
    odpC_ORIENTATION_DEP
};

enum odpCDisplayTypeEnm
{
    odpC_VIEW_MODE,
    odpC_PROBE_MODE,
    odpC_DISPLAY_MODE
};

enum odpCPlotStateEnm
{
    odpC_NONE = 0x0000,
    odpC_UNDEFORMED = 0x0001,
    odpC_DEFORMED = 0x0002,
    odpC_CONTOURS_ON_UNDEF = 0x0004,
    odpC_CONTOURS_ON_DEF = 0x0008,
    odpC_SYMBOLS_ON_UNDEF = 0x0010,
    odpC_SYMBOLS_ON_DEF = 0x0020,
    odpC_ORIENT_ON_UNDEF = 0x0040,
    odpC_ORIENT_ON_DEF = 0x0080,
    // the following are used for utils
    odpC_UNDEF_DEF = odpC_UNDEFORMED | odpC_DEFORMED,
    odpC_UNDEF_MASK = odpC_UNDEFORMED | odpC_CONTOURS_ON_UNDEF | odpC_SYMBOLS_ON_UNDEF | odpC_ORIENT_ON_UNDEF,
    odpC_DEF_MASK = odpC_DEFORMED | odpC_CONTOURS_ON_DEF | odpC_SYMBOLS_ON_DEF | odpC_ORIENT_ON_DEF,

    odpC_CONTOURS_DEF_UNDEF = odpC_CONTOURS_ON_DEF | odpC_UNDEFORMED,
    odpC_CONTOURS_UNDEF_DEF = odpC_CONTOURS_ON_UNDEF | odpC_DEFORMED,
    odpC_CONTOUR_MASK = odpC_CONTOURS_ON_UNDEF | odpC_CONTOURS_ON_DEF,

    odpC_SYMBOLS_DEF_UNDEF = odpC_SYMBOLS_ON_DEF | odpC_UNDEFORMED,
    odpC_SYMBOLS_UNDEF_DEF = odpC_SYMBOLS_ON_UNDEF | odpC_DEFORMED,
    odpC_SYMBOL_MASK = odpC_SYMBOLS_ON_UNDEF | odpC_SYMBOLS_ON_DEF,

    odpC_ORIENT_DEF_UNDEF = odpC_ORIENT_ON_DEF | odpC_UNDEFORMED,
    odpC_ORIENT_UNDEF_DEF = odpC_ORIENT_ON_UNDEF | odpC_DEFORMED,
    odpC_ORIENT_MASK = odpC_ORIENT_ON_UNDEF | odpC_ORIENT_ON_DEF,

    odpC_NO_UNDEF_MASK = odpC_CONTOURS_ON_UNDEF | odpC_SYMBOLS_ON_UNDEF | odpC_ORIENT_ON_UNDEF | odpC_DEF_MASK,
    odpC_NO_DEF_MASK = odpC_CONTOURS_ON_DEF | odpC_SYMBOLS_ON_DEF | odpC_ORIENT_ON_DEF | odpC_UNDEF_MASK,
    odpC_NO_CONT_UNDEF_MASK = odpC_UNDEFORMED | odpC_SYMBOLS_ON_UNDEF | odpC_ORIENT_ON_UNDEF | odpC_DEF_MASK,
    odpC_NO_CONT_DEF_MASK = odpC_DEFORMED | odpC_SYMBOLS_ON_DEF | odpC_ORIENT_ON_DEF | odpC_UNDEF_MASK,
    odpC_NO_SYMB_UNDEF_MASK = odpC_UNDEFORMED | odpC_CONTOURS_ON_UNDEF | odpC_ORIENT_ON_UNDEF | odpC_DEF_MASK,
    odpC_NO_SYMB_DEF_MASK = odpC_DEFORMED | odpC_CONTOURS_ON_DEF | odpC_ORIENT_ON_DEF | odpC_UNDEF_MASK,
    odpC_NO_ORI_UNDEF_MASK = odpC_UNDEFORMED | odpC_CONTOURS_ON_UNDEF | odpC_SYMBOLS_ON_UNDEF | odpC_DEF_MASK,
    odpC_NO_ORI_DEF_MASK = odpC_DEFORMED | odpC_CONTOURS_ON_DEF | odpC_SYMBOLS_ON_DEF | odpC_UNDEF_MASK,
    odpC_ALL_MASK = odpC_UNDEF_MASK | odpC_DEF_MASK
};

enum odpCOrientationEnm
{
    odpC_ORIENTATION_HORIZONTAL,
    odpC_ORIENTATION_VERTICAL
};

enum odpCArrowHeadEnm
{
    odpC_ARROW_NONE,
    odpC_ARROW_FILLED,
    odpC_ARROW_WIRE
};

enum odpCDeformedMagModeEnm
{
    odpC_DEFORMED_MAG_AUTO,
    odpC_DEFORMED_MAG_UNIFORM,
    odpC_DEFORMED_MAG_NONUNIFORM
};

enum odpCDeformedOffsetModeEnm
{
    odpC_DEFORMED_OFFSET_NONE,
    odpC_DEFORMED_OFFSET_UNIFORM,
    odpC_DEFORMED_OFFSET_NONUNIFORM
};

enum odpCContourStyleEnm
{
    odpC_CONTOUR_STYLE_CONTINUOUS,
    odpC_CONTOUR_STYLE_DISCRETE
};

enum odpCIntervalTypeEnm
{
    odpC_INTERVAL_TYPE_UNIFORM,
    odpC_INTERVAL_TYPE_LOG,
    odpC_INTERVAL_TYPE_USER_DEFINED
};

enum odpCContourMethodEnm
{
    odpC_CONTOUR_TEXTURE,
    odpC_CONTOUR_TESSELLATED
};


enum odpCArrowDisplayLengthEnm
{
    odpC_SHORT_ARROW = 0,
    odpC_MEDIUM_ARROW,
    odpC_LONG_ARROW,
    // DNOTE: All new enums must be added above this line
    odpC_MaxArrowDisplayLength
};

enum odpCShapeEnm
{
    odpC_SHAPE_DEFORMED,
    odpC_SHAPE_UNDEFORMED,
    odpC_SHAPE_DISPLAYBODY
};


enum odpCTickmarkAxisLengthEnm
{
    odpC_SHORT_AXIS,
    odpC_MEDIUM_AXIS,
    odpC_LONG_AXIS
};

enum odpCTickmarkOrientationEnm
{
    odpC_ORIENTATION_N1,
    odpC_ORIENTATION_N2
};

enum odpCNormalDisplayEnm
{
    odpC_ELEMENT,
    odpC_SURFACE
};

enum odpCSetTypeEnm
{
    odpC_SETTYPE_ELEMENT,
    odpC_SETTYPE_NODE,
    odpC_SETTYPE_SURFACE,
    odpC_SETTYPE_ETYPE,
    odpC_SETTYPE_SECTION,
    odpC_SETTYPE_MATERIAL,
    odpC_SETTYPE_LAYUP,
    odpC_SETTYPE_PLY
};

enum odpCImageRepeatModeEnm
{
    odpC_MIRROR_RECT_CIRC,
    odpC_MIRROR_CIRC_RECT,
    odpC_RECT_MIRROR_CIRC,
    odpC_RECT_CIRC_MIRROR,
    odpC_CIRC_MIRROR_RECT,
    odpC_CIRC_RECT_MIRROR
};

enum odpCAxisEnm
{
    odpC_XAXIS = 1,
    odpC_YAXIS,
    odpC_ZAXIS
};

enum odpCCsysTypeEnm
{
    odpC_GLOBAL,
    odpC_LOCAL
};

enum odpCShpRefinementLevelEnm
{
    odpC_EXTRA_COARSE_REFINEMENT = 0,
    odpC_COARSE_REFINEMENT,
    odpC_MEDIUM_REFINEMENT,
    odpC_FINE_REFINEMENT,
    odpC_EXTRA_FINE_REFINEMENT,
    // DNOTE: All new enums must be added above this line
    odpC_MaxShapeRefinement
};

enum odpCShpScalarUseEnm
{
    odpC_IGNORE_SCALAR = 0,
    odpC_FACE_SCALAR,
    odpC_NODAL_SCALAR
};

enum odpCShpRenderActionTypeEnm
{
    odpC_G3D_PRIMITIVE = 0,
    odpC_GNW_PRIMITIVE,
    odpC_VERTEX,
    odpC_NORMAL,
    odpC_COLOR,
    odpC_SCALAR,
    odpC_STRING,
    odpC_MARKER,
    odpC_XFORM,
    odpC_LIGHTING,
    odpC_LINE_THICKNESS,
    odpC_LINE_STYLE,
    odpC_DEPTH_TEST,
    odpC_BLEND,
    odpC_END
};

enum odpCShpRenderEndTypeEnm
{
    odpC_G3D_END = 0,
    odpC_GNW_END
};

enum odpCShpDepthTestEnm
{
    odpC_DEPTH_TEST_OFF = 0,
    odpC_DEPTH_TEST_ON
};

enum odpCShpBlendEnm
{
    odpC_BLEND_FALSE = 0,
    odpC_BLEND_TRUE
};



enum odpCShpRenderStyleEnm
{
    odpC_RENDER_WIREFRAME,
    odpC_RENDER_HIDDEN,
    odpC_RENDER_FILLED,
    odpC_RENDER_SHADED
};

enum odpCShpVisibleEdgeEnm
{
    odpC_EDGES_NONE,
    odpC_EDGES_FREE,
    odpC_EDGES_FEATURE,
    odpC_EDGES_EXTERIOR,
    odpC_EDGES_ALL
};


enum odpCCutTypeEnm
{
    odpC_NO_CUT = 0,
    odpC_CUT_PLANE,
    odpC_CUT_CYLINDER,
    odpC_CUT_SPHERE,
    odpC_CUT_ISOSURFACE
};

enum odpCCutAxisEnm
{
    odpC_CUT_AXIS_0 = 0,
    odpC_CUT_AXIS_1,
    odpC_CUT_AXIS_2
};

enum odpCCutMotionTypeEnm
{
    odpC_TRANSLATE = 0,
    odpC_ROTATE
};

enum odpCCutReferenceFrameEnm
{
    odpC_FIRST_FRAME = 0,
    odpC_LAST_FRAME,
    odpC_CURRENT_FRAME
};

enum odpCCutModeEnm
{
    odpC_CUTNONE = 0,
    odpC_CUTABOVE = 1,
    odpC_CUTBELOW = 2,
    odpC_CUTCAP = 4,
    odpC_CUTABOVE_CAP = 5,
    odpC_CUTBELOW_CAP = 6,
    odpC_CUTALL = 7,
    odpC_CUTXFEM = 8,
    odpC_CUTXFEM_ABOVE = 9,
    odpC_CUTXFEM_BELOW = 10,
    odpC_CUTXFEM_CAP = 12,
    odpC_CUTXFEM_ABOVECAP = 13,
    odpC_CUTXFEM_BELOWCAP = 14
};

enum odpCFreeBodyCutThruEnm
{
    odpC_CURRENT_DISPLAY_GROUP,
    odpC_WHOLE_MODEL
};

enum odpCFreeBodyStepThruEnm
{
    odpC_ACTIVE_CUT_RANGE,
    odpC_PREDEFINED_PATH
};

enum odpCFreeBodyScaleModeEnm
{
    odpC_SCALE_BY_MODEL_SIZE,
    odpC_SCALE_BY_SCREEN_SIZE
};

enum odpCFreeBodyArrowVariationEnm
{
    odpC_BY_VALUE,
    odpC_UNIFORM
};

enum odpCAllFramesEnm
{
    odpC_ALLFrames = 0
};

enum odpCODBValuesEnm
{
    odpC_ODBValues = 0
};

enum odpCVectorDisplayQuantityEnm
{
    odpC_VECTOR_DISPLAY_RESULTANT,
    odpC_VECTOR_DISPLAY_SELECTED
};

enum odpCConstraintEnm
{

};

#endif /* odpCEnums_h */