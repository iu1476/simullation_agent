/* -*- mode: c++ -*- */
#ifndef g3dTypes_h
#define g3dTypes_h

//
// SECTION: Includes
//

// begin local includes


//
// SECTION: Enums
//

enum g3dApertureTypeEnum
{
    g3d_Click,
    g3d_DragBox
};


enum g3dPrimitiveEnum  // Do not change order or start.
{
    g3d_Points = 0,
    g3d_Lines,
    g3d_LineLoop,
    g3d_LineStrip,
    g3d_Tris,
    g3d_TriStrip,
    g3d_TriFan,
    g3d_Quads,
    g3d_QuadStrip,
    g3d_Polygon,
    g3d_DisplayList
};

enum g3dHitCriteriaEnum
{
    g3d_Inside = 0,
    g3d_InsideCrossing,
    g3d_Crossing,
    g3d_OutsideCrossing,
    g3d_Outside
};

enum g3dSketchPaletteEnum
{
    g3d_SketchSelected = 0, // red
    g3d_SketchPreSelect1,   // yellow
    g3d_SketchPreSelect2,   // white
    g3d_SketchPreSelect     // orange
};

enum g3dMarkerSizeEnum
{
    g3d_SmallMarker = 0,
    g3d_MediumMarker,
    g3d_LargeMarker,
    g3d_DefaultMarkerSize
};

enum g3dLineThicknessEnum
{
    g3d_VeryThinLine = 0,
    g3d_ThinLine,
    g3d_MediumLine,
    g3d_ThickLine
};

enum g3dMarkerEnum
{
    // The 4 originals. Name probably could be better, but they
    // will not be changed now (grandfather clause).

    // All upto g3d_XMarker is used by the visualizer.
    // Please do not change this order.    
    g3d_FilledCircleMarker = 0,
    g3d_FilledSquareMarker,
    g3d_FilledDiamondMarker,
    g3d_FilledTriMarker,
    g3d_CircleMarker,
    g3d_SquareMarker,
    g3d_DiamondMarker,
    g3d_TriMarker,
    g3d_CrossMarker,
    g3d_XMarker,

    g3d_PointMarker, // same as g3d_FilledCircleMarker

    g3d_SlashMarker,

    g3d_PerpMarker, // perpendicular

    // g3d_DefaultMarker is used to set g3d_NumMarkers below
    g3d_DefaultMarker // used as undefined default
};

enum g3dLineStyleEnum
{
    g3d_SolidLine = 0,
    g3d_DashedLine,
    g3d_DottedLine,
    g3d_DashDotLine
};

enum g3dCmpFuncEnum  // Do not change order or start.
{
    g3d_Never = 0,
    g3d_Less,
    g3d_Equal,
    g3d_LEqual,
    g3d_Greater,
    g3d_NotEqual,
    g3d_GEqual,
    g3d_Always
};

enum g3dPresetColorEnum
{
    g3d_Black = 0,
    g3d_Red,
    g3d_Green,
    g3d_Blue,
    g3d_Cyan,
    g3d_Magenta,
    g3d_Yellow,
    g3d_White,
    g3d_Grey10,
    g3d_Grey20,
    g3d_Grey30,
    g3d_Grey40,
    g3d_Grey50,
    g3d_Grey60,
    g3d_Grey70,
    g3d_Grey80,
    g3d_Grey90,
    // DNOTE: Add any new color enums before this line.
    g3d_LastColor, // DNOTE: Use this to loop over max colors
    g3d_AsIs,
    g3d_Default,
    g3d_MaxColor // DNOTE: Use this to loop over max enums
};

enum g3dProjectionEnum
{
    Parallel = 0,   	// Historic name from g3d_Camera
    Perspective = 1,	// Historic name from g3d_Camera
    g3d_Parallel = 0,
    g3d_Perspective = 1
};

enum g3dClipResultEnum
{
    g3d_ClipTrivialAccept,
    g3d_ClipNonTrivialAccept,
    g3d_ClipTrivialReject,
    g3d_ClipNonTrivialReject,
    g3d_ClipEntering,
    g3d_ClipExiting
};


enum g3dSavedViewIdEnum
{
    g3d_Front = 0,
    g3d_Back,
    g3d_Top,
    g3d_Bottom,
    g3d_Left,
    g3d_Right,
	g3d_Left2,
	g3d_Right2,
	g3d_Top2,
    g3d_Iso,
	g3d_Iso2,
    g3d_User1,
    g3d_User2,
    g3d_User3,
    g3d_User4
};

//
// SECTION: Constants
//

const int  g3dNumMarkers = (int)g3d_DefaultMarker;

const bool g3dOff = false;
const bool g3dOn = true;

const int  g3dMaxNumLights = 6;

#endif
