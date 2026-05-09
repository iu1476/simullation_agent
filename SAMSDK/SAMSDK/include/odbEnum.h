#ifndef odbEnum_h
#define odbEnum_h

// Begin local includes
#include <cowList.h>
#include <odbSequence.h>
#include <omuPrimEnum.h>
// End local includes

class odbEnum
{
public:
    enum odbSetTypeEnum 
    {
        NODE_SET,
        ELEMENT_SET,
        SURFACE_SET
    };

    enum odbAnalysisCodeEnum 
    {
        UNKNOWN_ANALYSIS_CODE,
        ABAQUS_STANDARD,
        ABAQUS_EXPLICIT,
        ABAQUS_CFD
    };

    enum odbPrecisionEnum 
    {
        SINGLE_PRECISION,
        DOUBLE_PRECISION
    };

    enum odbElementFaceEnum
    {
        FACE_UNKNOWN = 0,
        END1 = 1,
        END2,
        END3,
        FACE1 = 11,
        FACE2,
        FACE3,
        FACE4,
        FACE5,
        FACE6,
        EDGE1 = 101,
        EDGE2,
        EDGE3,
        EDGE4,
        SPOS = 1001,
        SNEG = 1002,
        SIDE1 = 1001, // = SPOS
        SIDE2 = 1002, // = SNEG
        DOUBLE_SIDED = 1003 // = DOUBLE SIDED SHELLS
    };


    enum odbDataTypeEnum 
    {
        BOOLEAN,
        INTEGER,
        SCALAR,
        VECTOR,
        MATRIX,
        TENSOR_3D_FULL,
        TENSOR_3D_PLANAR,
        TENSOR_3D_SURFACE,
        TENSOR_2D_PLANAR,
        TENSOR_2D_SURFACE,
        QUATERNION_3D,
        QUATERNION_2D,
        UNDEFINED_DATATYPE
    };

    enum odbDataSubtypeEnum 
    {
        UNDEFINED_DATASUBTYPE,
        SYMMETRIC_MATRIX
    };


    enum odbResultPositionEnum 
    {
        UNDEFINED_POSITION,
        NODAL,
        ELEMENT_NODAL,
        INTEGRATION_POINT,
        CENTROID,
        ELEMENT_FACE,
        ELEMENT_FACE_INTEGRATION_POINT,
        SURFACE_INTEGRATION_POINT,
        WHOLE_ELEMENT,
        WHOLE_REGION,
        WHOLE_PART_INSTANCE,
        WHOLE_MODEL,
        GENERAL_PARTICLE,
        SURFACE_FACET,
        SURFACE_NODAL,
        NUM_OUTPUT_POSITION
    };

    enum odbDatumCsysTypeEnum 
    {
        UNKNOWN_CSYSTYPE = 0,
        CARTESIAN,
        CYLINDRICAL,
        SPHERICAL
    };


    enum odbInvariantEnum 
    {
        UNDEFINED_INVARIANT,
        MAX_PRINCIPAL,
        MID_PRINCIPAL,
        MIN_PRINCIPAL,
        MISES,
        TRESCA,
        PRESS,
        INV3,
        MAGNITUDE,
        MAX_INPLANE_PRINCIPAL,
        MIN_INPLANE_PRINCIPAL,
        OUTOFPLANE_PRINCIPAL
    };


    enum odbPartTypeEnum 
    {
        DEFORMABLE_BODY,
        DISCRETE_RIGID_SURFACE,
        ANALYTIC_RIGID_SURFACE
    };


    enum odbDimensionEnum 
    {
        THREE_D,
        TWO_D_PLANAR,
        AXISYMMETRIC,
        UNKNOWN_DIMENSION
    };


    enum odbDomainEnum 
    {
        TIME,
        FREQUENCY,
        MODAL,
        ARC_LENGTH
    };


    enum odbMatchEnum 
    {
        CLOSEST,
        BEFORE,
        AFTER,
        EXACT
    };

    enum odbMathOperationEnum {
        MULTIPLY,
        DIVIDE,
        SUBTRACT,
        ADD,
        POWER,
        ABS,
        AMP,
        PHASE,
        RE,
        IM,
        ACOS,
        ASIN,
        ATAN,
        COS,
        SIN,
        TAN,
        DEGREE_TO_RADIAN,
        RADIAN_TO_DEGREE,
        EXP,
        EXP10,
        LOG,
        LOG10,
        SQRT,
        TRANSPOSE     // matrix transposition
    };


    enum odbXYSourceTypeEnm 
    {
        FROM_ODB = 0,
        FROM_ASCII_FILE,
        FROM_KEYBOARD,
        FROM_OPERATION,
        FROM_USER_DEFINED
    };

    enum odbProductAddOnEnum 
    {
        AQUA,
        DESIGN,
        BIORID,
        CEL,
        SOLITER
    };

    enum odbAxisEnum {
        AXIS_1,
        AXIS_2,
        AXIS_3
    };

    enum odbStackDirectionEnum {
        STACK_1,
        STACK_2,
        STACK_3,
        STACK_ORIENTATION
    };

    enum odbOrientationMethodEnum
    {
        N1_COSINES,
        CSYS,
        VECT
    };


    enum odbElementGeometryClass
    {
        UNKNOWN = 0,
        MASS,
        PLOT,
        TWO_NODE_WELD,
        TWO_NODE_RIGID,
        SPRING,
        BAR2,
        BAR3,
        BEAM2,
        BEAM3,
        TRIA3,
        QUAD4,
        TRIA6,
        QUAD8,
        TETRA4,
        PENTA6,
        HEX8,
        TETRA10,
        PENTA15,
        HEX20
    };

    enum odbApiType
    {
        odb_MATERIAL,
        odb_SECTION,
        odb_AMPLITUDE,
        odb_FILTER
    };

    enum odbRelativePositionEnm
    {
        BOTTOM_LEFT,
        BOTTOM_CENTER,
        BOTTOM_RIGHT,
        CENTER_LEFT,
        CENTER_CENTER,
        CENTER_RIGHT,
        TOP_LEFT,
        TOP_CENTER,
        TOP_RIGHT
    };


    enum odbArrowHeadStyleEnm
    {
        ARROW,
        FILLED_ARROW,
        HOLLOW_CIRCLE,
        FILLED_CIRCLE,
        HOLLOW_DIAMOND,
        FILLED_DIAMOND,
        HOLLOW_SQUARE,
        FILLED_SQUARE,
        NO_HEAD
    };

    enum odbLineStyleEnm
    {
        SOLID,
        DOTTED,
        DASHED,
        DOT_DASH,
        NO_LINE
    };

    enum odbLineThicknessEnm
    {
        VERY_THIN,
        THIN,
        MEDIUM_THICK,
        THICK
    };

    enum odbBackgroundStyleEnm
    {
        TRANSPARENT_BACKGROUND,
        MATCH,
        OTHER
    };

    enum odbLineJustificationEnm
    {
        JUSTIFY_LEFT,
        JUSTIFY_CENTER,
        JUSTIFY_RIGHT
    };

    enum odbBoxEnm
    {
        OFF,
        ON
    };

    // Use typedefs here as the use of the _DECL macros does not work
    // inside a class and for nested types
    typedef cowList<odbElementFaceEnum> odbSeqEF;
    typedef odbSequence<odbElementFaceEnum, odbSeqEF> odbSequenceEF;

    typedef cowList<odbSeqEF> odbSeqSeqEF;
    typedef odbSequence<odbSequenceEF, odbSeqSeqEF> odbSeqSequenceEF;

    typedef cowList<odbInvariantEnum> odbSeqInv;
    typedef odbSequence<odbInvariantEnum, odbSeqInv> odbSequenceInv;

    typedef cowList<odbProductAddOnEnum> odbSeqPAO;
    typedef odbSequence<odbProductAddOnEnum, odbSeqPAO> odbSequencePAO;

};

typedef odbEnum::odbSequenceInv odbSequenceInvariant;
typedef odbEnum::odbSequenceEF odbSequenceElementFace;
typedef odbEnum::odbSeqSequenceEF odbSequenceSequenceElementFace;
typedef odbEnum::odbSequencePAO odbSequenceProductAddOn;
typedef odbEnum::odbApiType odbApiTypeEnm;

// Typedefs for symbolic constants
typedef omuPrimEnum<odbEnum::odbAnalysisCodeEnum, 1>  odbAnalysisCodeConst;
typedef omuPrimEnum<odbEnum::odbPrecisionEnum, 1>     odbPrecisionConst;
typedef omuPrimEnum<odbEnum::odbProductAddOnEnum, 1>  odbProductAddOnConst;
typedef omuPrimEnum<odbEnum::odbDimensionEnum, 1>     odbDimensionConst;
typedef omuPrimEnum<odbEnum::odbPartTypeEnum, 1>      odbPartTypeConst;
typedef omuPrimEnum<odbEnum::odbDomainEnum, 1>        odbDomainConst;
typedef omuPrimEnum<odbEnum::odbDataTypeEnum, 1>      odbDataTypeConst;
typedef omuPrimEnum<odbEnum::odbDataSubtypeEnum, 1>   odbDataSubtypeConst;
typedef omuPrimEnum<odbEnum::odbResultPositionEnum, 1> odbResultPositionConst;
typedef omuPrimEnum<odbEnum::odbInvariantEnum, 1>     odbInvariantConst;
typedef omuPrimEnum<odbEnum::odbElementFaceEnum, 1>   odbElementFaceConst;

#endif // odbEnum_h