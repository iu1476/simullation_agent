/* -*- mode: c++ -*- */
#ifndef sktKSymConst_h
#define sktKSymConst_h

//
// Begin Local Includes
//
#include <omuPrimEnum.h>
#include <skeTypes.h>
#include <gmlBaseSketch.h>

enum sktKSketchTypeEnm
{
    sktK_StandAlone,
    sktK_SuperImpose,
    sktK_ViewNormal,
    sktK_ViewAxisym,
    sktK_StandAloneNoShow   // temp hack
};

enum sktKTrimCurveEnm
{
    sktK_Default = 0,
    sktK_ParametricData,
    sktK_3DimData
};

enum sktKIgesFlavorEnm
{
    sktK_Standard = 0,
    sktK_Autocad,
    sktK_Solidworks,
    sktK_Jama,
    sktK_Msbo
};

enum sktKProjectionFilterEnm
{
    sktK_AllEdges = 0,
    sktK_CoplanarEdges
};

enum sktKOrientationEnm
{
    sktK_OnRight = gml_SketchOnRight,
    sktK_OnLeft,
    sktK_OnTop,
    sktK_OnBottom
};

enum sktKArcDirectionEnm
{
    sktK_ClockwiseArc = 50,
    sktK_CounterClockwiseArc
};

typedef omuPrimEnum<sktKSketchTypeEnm, 1>  sktKSketchTypeConst;
typedef omuPrimEnum<sktKTrimCurveEnm, 1> sktKTrimCurveConst;
typedef omuPrimEnum<sktKIgesFlavorEnm, 1> sktKIgesFlavorConst;
typedef omuPrimEnum<sktKProjectionFilterEnm, 1> sktKProjectionFilterConst;
typedef omuPrimEnum<sktKOrientationEnm, 1> sktKOrientationConst;
typedef omuPrimEnum<sktKArcDirectionEnm, 1> sktKArcDirectionConst;

#endif  // #ifdef sktKSymConst_h