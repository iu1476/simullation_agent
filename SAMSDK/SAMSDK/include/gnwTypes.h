#ifndef gnwTypes_h
#define gnwTypes_h


//
// Includes
//

// begin local includes

//
// Enumerations
//

// The number after the primitive type indicates the order of the shape:
//    2 - quadratic
//    3 - cubic

enum gnwGRPrimitiveEnum
{
    gnw_Points = 0,
    gnw_Lines,
    gnw_Lines2,
    gnw_Lines3,
    gnw_LineStrip,
    gnw_Line2Strip,
    gnw_Line3Strip,
    gnw_Tris,
    gnw_Tris2,
    gnw_TriStrip,
    gnw_Tri2Strip,
    gnw_TriFan,
    gnw_Tri2Fan,
    gnw_Quads,
    gnw_Quads2,
    gnw_Quads9,
    gnw_QuadStrip,
    gnw_Quad2Strip,
    gnw_Quad9Strip,
    gnw_Hexs,
    gnw_Hexs2,
    gnw_HexStrip,
    gnw_Hex2Strip,
    gnw_Prisms,
    gnw_Prisms2,
    gnw_PrismStrip,
    gnw_Prism2Strip,
    gnw_Tetras,
    gnw_Tetras2
};



// DNOTE: WARNING: The following enumeration must have enumerators that can
//                 serve as indexes into a normal 'C++' array.
#define gnwNumDataStreams  8

enum gnwDataStreamEnum
{
    gnw_OrdinalStream = 0,
    gnw_CardinalStream,
    gnw_BoolStream,
    gnw_ColorStream,
    gnw_NormalStream,
    gnw_ScalarStream,
    gnw_VectorStream,
    gnw_TensorStream
};


enum gnwSpectrumEnum
{
    gnw_BlackToWhite = 0,
    gnw_BlueToRed,
    gnw_Rainbow,
    gnw_WhiteToBlack,
    gnw_RedToBlue,
    gnw_ReversedRainbow,
    gnw_WrapAround
};


//
// Typedef
//

typedef int gnwPin;
typedef int gnwIdx;

//
// Constants
//


#define gnwNumOrdinalPins       2
#define gnwNumCardinalPins      2
#define gnwNumBoolPins          1
#define gnwNumColorPins         1
#define gnwNumNormalPins        1
#define gnwNumScalarPins        3
#define gnwNumVectorPins        3
#define gnwNumTensorPins        3

#define gnwMaxPins              3

// DNOTE: Max contour levels: Must be kept consistent with gui.
#define gnwMaxNumContours     24

// DNOTE: Max number indices in DataMapper
#define gnwMaxNumDataIndex    256

#endif // gnwTypes_h