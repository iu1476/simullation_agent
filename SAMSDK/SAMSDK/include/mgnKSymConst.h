/* -*- mode: c++ -*- */
#ifndef mgnKSymConst_h
#define mgnKSymConst_h

//
// Begin Local Includes
//
#include <omuPrimEnum.h>
#include <omuSymConst.h>
#include <gmeTypes.h>
#include <caxMeshPropData.h>

//
//  Mesh Smoothing enumeration
//

enum mgnKMeshSmoothEnm
{
    mgnK_SmoothingOff=0,
    mgnK_SmoothingOn=1,
    mgnK_SmoothingAsIs=2
};

//
//  Solution-dependent seeding criteria
//

enum mgnKSeedCriteriaEnm
{
    mgnK_CurvatureBased,
    mgnK_GradientBased
};


enum mgnKSeedDependenceEnm
{
    mgnK_TemperatureBased,
    mgnK_StressBased
};


//
//  Seed constraint enumeration
//

enum mgnKSeedConstraintEnm
{
    mgnK_MaintainSeedConstr,
    mgnK_RelaxSeedConstr
};

enum mgnKSeedConstrOverrideEnm
{
    mgnK_MaintainSeeds,
    mgnK_RelaxSeeds
};

enum mgnKMeshTechEnm
{
    mgnK_ApplyUserTech,
    mgnK_ApplySysTech
};




enum mgnKEdgeSenseEnm
{
    mgnK_End1,
    mgnK_End2
};


enum mgnKForwardSenseEnm
{
    mgnK_Reverse = 0,
    mgnK_Forward
};


enum mgnKMeshControlAttribEnm
{
    mgnK_ElemShape = 0,
    mgnK_Technique,
    mgnK_Algorithm,
    mgnK_MinTransition
};

enum mgnKSizeGrowthEnm
{
    mgnK_Moderate = 0,
    mgnK_Maximum
};

enum mgnKEdgeSeedAttribEnm
{
    mgnK_EdgeSeedingMethod = 0,
    mgnK_Number,
    mgnK_AverageSize,
    mgnK_BiasRatio,
    mgnK_BiasMinSize,
    mgnK_BiasMaxSize,
    mgnK_VertexAdjToSmallestElem,
    mgnK_EdgeConstraint,
    mgnK_EdgeSeedBiasMethod,
    mgnK_SmallestElemLocation,
    mgnK_EdgeSeedDeviationFactor,
    mgnK_EdgeSeedMinSizeFactor
};

enum mgnKPartSeedAttribEnm
{
    mgnK_Size = 0,
    mgnK_DeviationFactor,
    mgnK_MinSizeFactor,
    mgnK_DefaultSize
};


enum mgnKEdgeSeedingMethodEnm
{
    mgnK_UniformByNumber = 0,
    mgnK_UniformBySize,
    mgnK_CurvatureBasedBySize,
    mgnK_Biased,
    mgnK_UnseededEdge
};

enum mgnKPickedEntitiesTypeEnm
{
    mgnK_EntireModel = 0,
    mgnK_PartInstances,
    mgnK_GeometricRegions,
    mgnK_Elements
};

enum mgnKRelativeAccuracyEnm
{
    mgnK_Low = 0,
    mgnK_Medium,
    mgnK_High,
    mgnK_None
};


enum mgnKSmallestElemLocationEnm
{
    mgnK_SmallestUnknown,
    mgnK_SmallestAtCenter,
    mgnK_SmallestAtEnds
};


enum mgnKSeedParamStatusEnm
{
    mgnK_Asis
};

//
// Symbolic Constants for EdgeDensityStatus
//

typedef omuPrimEnum<caxSeedStatus,1>         mgnKEdgeDensityStatusConst;
typedef omuPrimEnum<mgnKSeedCriteriaEnm,1>   mgnKSeedCriteriaConst;
typedef omuPrimEnum<mgnKSeedDependenceEnm,1> mgnKSeedDependenceConst;
typedef omuPrimEnum<mgnKMeshSmoothEnm,1>     mgnKMeshSmoothConst;
typedef omuOnOffConst mgnKSeedConstrOverrideConst;
typedef omuOnOffConst mgnKMeshTechConst;
typedef omuPrimEnum<mgnKEdgeSenseEnm,1>      mgnKEdgeSenseConst;
typedef omuPrimEnum<gmeMQMType,1>            mgnKMeshQualityConst;
typedef omuPrimEnum<caxGeomOrder,1>          mgnKMeshOrderConst;
typedef omuPrimEnum<caxMeshTopology,1>       mgnKElemShapeConst;
typedef omuPrimEnum<caxMeshTechnique,1>      mgnKMeshTechniqueConst;
typedef omuPrimEnum<caxMeshAlgorithm,1>      mgnKMeshAlgorithmConst;
typedef omuPrimEnum<caxElemLibrary,1>        mgnKElemLibraryConst;
typedef omuPrimEnum<caxKinematicSplit,1>     mgnKKinematicSplitConst;
typedef omuPrimEnum<caxHourglassControl,1>   mgnKHourglassControlConst;
typedef omuPrimEnum<caxDistortionControl,1>  mgnKDistortionControlConst;
typedef omuPrimEnum<caxStressRate,1>         mgnKStressRateConst;
typedef omuPrimEnum<mgnKForwardSenseEnm,1>   mgnKForwardSenseConst;
typedef omuPrimEnum<mgnKSizeGrowthEnm,1>     mgnKSizeGrowthConst;
typedef omuPrimEnum<mgnKMeshControlAttribEnm,1>  mgnKMeshControlAttribConst;
typedef omuPrimEnum<mgnKEdgeSeedAttribEnm,1>  mgnKEdgeSeedAttribConst;
typedef omuPrimEnum<mgnKPartSeedAttribEnm,1>  mgnKPartSeedAttribConst;
typedef omuPrimEnum<mgnKEdgeSeedingMethodEnm,1> mgnKEdgeSeedingMethodConst;
typedef omuPrimEnum<caxElemDeletion,1>       mgnKElemDeletionConst;
typedef omuPrimEnum<mgnKRelativeAccuracyEnm,1> mgnKRelativeAccuracyConst;
typedef omuPrimEnum<mgnKSeedParamStatusEnm,1> mgnKSeedParamStatusConst;
typedef omuPrimEnum<caxSeedBiasMethod,1>     mgnKSeedBiasMethodConst;
typedef omuPrimEnum<mgnKSmallestElemLocationEnm,1> mgnKSmallestElemLocationConst;

#endif  // #ifdef mgnKSymConst_h
