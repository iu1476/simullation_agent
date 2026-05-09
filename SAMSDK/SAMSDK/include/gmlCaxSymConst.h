/* -*- mode: c++ -*- */
#ifndef gmlCaxSymConst_h
#define gmlCaxSymConst_h


// This file defines the corresponding omuPrimEnum types for a number of
// enum's defined by module/cax/caxEnum.h.  Those omuPrimEnum types cannot be
// defined inside module/cax due to dependency issues.


// Begin Local Includes

#include <caxEnum.h>
#include <omuPrimEnum.h>
#include <omuPrimBool.h>


// Symbolic Constants
// Note: The following templates are already instantiated by
//       mgnK_SymConst.{h,C}:
//           omuPrimEnum<caxElemLibrary,2>
//           omuPrimEnum<caxGeomOrder,2>
//           omuPrimEnum<caxHourglassControl,2>
//           omuPrimEnum<caxDistortionControl,2>
//           omuPrimEnum<caxKinematicSplit,2>
//           omuPrimEnum<caxMeshAlgorithm,1>
//           omuPrimEnum<caxMeshTechnique,1>
//           omuPrimEnum<caxMeshTopology,1>
//           omuPrimEnum<caxSeedCreator,1>
//           omuPrimEnum<caxSeedStatus,1>
//           omuPrimEnum<caxStressRate,1>

typedef omuPrimEnum<caxBlendType,1>         gmlBlendTypeConst;
typedef omuPrimEnum<caxBodyPrecision,1>     gmlBodyPrecisionConst;
typedef omuPrimEnum<caxDistortionControl,2> gmlDistortionControlConst;
typedef omuPrimEnum<caxElemLibrary,2>       gmlElemLibraryConst;
typedef omuPrimEnum<caxGeomOrder,2>         gmlGeomOrderConst;
typedef omuPrimEnum<caxHourglassControl,2>  gmlHourglassControlConst;
typedef omuPrimEnum<caxKinematicSplit,2>    gmlKinematicSplitConst;
typedef omuPrimEnum<caxMeshAlgorithm,2>     gmlMeshAlgorithmConst;
typedef omuPrimEnum<caxMeshTechnique,2>     gmlMeshTechniqueConst;
typedef omuPrimEnum<caxMeshTopology,2>      gmlMeshTopologyConst;
typedef omuPrimEnum<caxMeshTransition,1>    gmlMeshTransitionConst;
typedef omuPrimEnum<caxAllowStructAlg,1>    gmlAllowStructAlgConst;
typedef omuPrimEnum<caxMigrationType,1>     gmlMigrationTypeConst;
typedef omuPrimEnum<caxPartPropKind,1>      gmlPartPropKindConst;
typedef omuPrimEnum<caxPropertyKind,1>      gmlPropertyKindConst;
typedef omuPrimEnum<caxSeedBiasMethod,2>    gmlSeedBiasMethodConst;
typedef omuPrimEnum<caxSeedCreator,1>       gmlSeedCreatorConst;
typedef omuPrimEnum<caxSeedStatus,2>        gmlSeedStatusConst;
typedef omuPrimEnum<caxSeedType,2>          gmlSeedTypeConst;
typedef omuPrimEnum<caxSoAccuracy,1>        gmlSoAccuracyConst;
typedef omuPrimEnum<caxStressRate,2>        gmlStressRateConst;
typedef omuPrimEnum<caxElemDeletion,2>      gmlElemDeletionConst;

#endif  // #ifdef gmlcaxSymConst_h
