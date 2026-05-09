/* -*- mode: c++ -*- */
#ifndef skcKSymConst_h
#define skcKSymConst_h

//
// Begin Local Includes
//
#include <omuPrimEnum.h>
#include <skcTypes.h>
#include <gmlBaseSketch.h>
#include <sesCSketchCmd.h>

enum skcKSketchTypeEnm
{
    skcK_StandAlone,
    skcK_SuperImpose,
    skcK_ViewNormal,
    skcK_ViewAxisym,
    skcK_StandAloneNoShow   // temp hack
};


enum skcKTrimCurveEnm
{
    skcK_Default = 0,
    skcK_ParametricData,
    skcK_3DimData
};

enum skcKIgesFlavorEnm
{
    skcK_Standard = 0,
    skcK_Autocad,
    skcK_Solidworks,
    skcK_Jama,
    skcK_Msbo
};

enum skcKProjectionFilterEnm
{
    skcK_AllEdges = 0,
    skcK_CoplanarEdges
};

enum skcKOrientationEnm
{
    skcK_OnRight = gml_SketchOnRight,
    skcK_OnLeft,
    skcK_OnTop,
    skcK_OnBottom
};

enum skcKArcDirectionEnm
{
    skcK_ClockwiseArc = 50,
    skcK_CounterClockwiseArc
};

//options for auto constrain and auto dimension
enum skcKConstrainOptionsEnm
{
    skcK_AutoConParallel,
    skcK_AutoConPerpendicular,
    skcK_AutoConIdentical,
    skcK_AutoConTangent,
    skcK_AutoConConcentric,
    skcK_AutoConEqualRadius
};

enum skcKDimensionOptionsEnm
{
    skcK_AutoDimPtPtDistance,
    skcK_AutoDimPtLineDistance,
    skcK_AutoDimLineLineDistance,
    skcK_AutoDimAngle,
    skcK_AutoDimRadius
};

enum skcKSketchGeomTypeEnm
{
    skcK_Regular,
    skcK_Reference,
    skcK_Construction
};

enum skcKSketchCurveTypeEnm
{
    skcK_Arc,
    skcK_Circle,
    skcK_Ellipse,
    skcK_Line,
    skcK_Spline
};

typedef omuPrimEnum<skcKSketchTypeEnm, 1> skcKSketchTypeConst;
typedef omuPrimEnum<skcKTrimCurveEnm, 1> skcKTrimCurveConst;
typedef omuPrimEnum<skcKIgesFlavorEnm, 1> skcKIgesFlavorConst;
typedef omuPrimEnum<skcKProjectionFilterEnm, 1> skcKProjectionFilterConst;
typedef omuPrimEnum<skcKOrientationEnm, 1> skcKOrientationConst;
typedef omuPrimEnum<skcKArcDirectionEnm, 1> skcKArcDirectionConst;
typedef omuPrimEnum<skcSolutionType, 1> skcKSolutionTypeConst;
//auto constrain and autodimension options
typedef omuPrimEnum<skcKConstrainOptionsEnm, 1> skcKConstrainOptionsConst;
typedef omuPrimEnum<skcKDimensionOptionsEnm, 1> skcKDimensionOptionsConst;
typedef omuPrimEnum<skcKSketchGeomTypeEnm, 1> skcKSketchGeomTypeConst;
typedef omuPrimEnum<skcKSketchCurveTypeEnm, 1> skcKSketchCurveTypeConst;
#endif  // #ifdef skcKSymConst_h