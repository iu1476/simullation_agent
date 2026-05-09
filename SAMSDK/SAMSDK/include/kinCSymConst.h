/*   -*- mode: c++ -*-   */
#ifndef kinCSymConst_h
#define kinCSymConst_h

//
// Enumerated values and symbolic constants for interactions
//

// Begin local includes

#include <mdlPropagationStatus.h>
#include <mdlPropAttributeState.h>
#include <omuPrimEnum.h>

// Enums

enum kinCAnalysisTypeEnm
{
    kinC_EXPLICIT_ANALYSIS = 0,
    kinC_STANDARD_ANALYSIS
};

enum kinCSearchDomainTypeEnm
{
    kinC_WholeModelSearchDomain = 0,
    kinC_InstanceSearchDomain,
    kinC_ViewportSearchDomain,
    kinC_SurfaceSearchDomain,
    kinC_ManualSurfacePick
};

enum kinCModelEnm
{
    kinC_MODEL = 0,
    kinC_DISPLAYED_ENTITIES
};

enum kinCCategoryEnm
{
    kinC_MECHANICAL_INTERACTION,
    kinC_THERMAL_INTERACTION,
    kinC_OTHER_INTERACTION
};

enum kinCClearanceTypeEnm
{
    kinC_OMIT,
    kinC_BOLT,
    kinC_UNIFORM
};

enum kinCSlidingEnm
{
    kinC_SMALL_SLIDING,
    kinC_FINITE_SLIDING
};

enum kinCSlaveTypeEnm
{
    kinC_SLAVE_SURFACE,
    kinC_SLAVE_SET
};

enum kinCInterferenceTypeEnm
{
    kinC_NO_INTERFERENCE,
    kinC_SHRINK_FIT_INTERFERENCE,
    kinC_UNIFORM_INTERFERENCE
};

enum kinCInterferenceDirectionTypeEnm
{
    kinC_COMPUTED_INTERFERENCE_DIRECTION,
    kinC_SPECIFIED_INTERFERENCE_DIRECTION
};

enum kinCInitialClearanceEnm
{
    kinC_OMITTED_CLEARANCE,
    kinC_COMPUTED_CLEARANCE
};
enum kinCComputedEnm
{
    kinC_COMPUTED_DEFAULT
};

enum kinCCavityRadiationBlockingEnm
{
    kinC_BLOCKING_ALL,
    kinC_BLOCKING_NONE,
    kinC_BLOCKING_PARTIAL
};

enum kinCDefinitionEnm
{
    kinC_EMBEDDED_COEFF,
    kinC_PROPERTY_REF,
    kinC_USER_SUB,
    kinC_FIELD,
    kinC_DISCRETE_FIELD
};

enum kinCDistributionEnm
{
    kinC_UNIFORM_DISTRIB,
    kinC_ANALYTICAL_FIELD_DISTRIB,
    kinC_DISCRETE_FIELD_DISTRIB
};

enum kinCMechanicalConstraintEnm
{
    kinC_KINEMATIC,
    kinC_PENALTY
};

enum kinCStdAdjustEnm
{
    kinC_ADJUST_NONE,
    kinC_ADJUST_OVERCLOSED,
    kinC_ADJUST_TOLERANCE,
    kinC_ADJUST_SET
};

enum kinCDefaultOrValueEnm
{
    kinC_DEFAULT,
    kinC_SPECIFIED
};

enum kinCExplicitRegionTypeEnm
{
    kinC_LAGRANGIAN,
    kinC_SLIDING,
    kinC_EULERIAN
};

enum kinCConstrEnforcementEnm
{
    kinC_NODE_TO_SURFACE,
    kinC_SURFACE_TO_SURFACE
};

enum kinCAcousticDefEnm
{
    kinC_TABULAR,
    kinC_NONREFLECTING
};

enum kinCTableTypeEnm
{
    kinC_IMPEDANCE,
    kinC_ADMITTANCE
};

enum kinCNonreflTypeEnm
{
    kinC_PLANAR,
    kinC_IMPROVED,
    kinC_CIRCULAR,
    kinC_SPHERICAL,
    kinC_ELLIPTICAL,
    kinC_PROLATE
};

enum kinCIncidentDefEnm
{
    kinC_PRESSURE,
    kinC_ACCELERATION,
    kinC_UNDEX,
    kinC_CONWEP
};

enum kinCAutoContactDefaultTypeEnm
{
    kinC_CONTACT,
    kinC_TIE,
    kinC_CONTACT_STANDARD,
    kinC_CONTACT_EXPLICIT
};

enum kinCMeshedGeometrySearchTechniqueEnm
{
    kinC_USE_GEOMETRY,
    kinC_USE_MESH
};

enum kinCConstraintPositionEnm
{
    kinC_NODE_CENTERED,
    kinC_FACE_CENTERED
};

enum kinCContactTrackingEnm
{
    kinC_ONE_CONFIG,
    kinC_TWO_CONFIG
};

enum kinCSupplementaryContactEnm
{
    kinC_SELECTIVE,
    kinC_NEVER,
    kinC_ALWAYS
};

enum kinCSurfaceSmoothingEnm
{
    kinC_NONE,
    kinC_AUTOMATIC,
    //     kinC_MASTER,  // NYI in 6.8
    //     kinC_SLAVE,  // NYI in 6.8
    //     kinC_BOTH,  // NYI in 6.8
    kinC_SMOOTHING_NA // Intentionally not available for Python commands
};

enum kinCNodalDiameterEnm
{
    kinC_NODAL_DIAMETER_ALL,
    kinC_NODAL_DIAMETER_SPECIFIED
};

enum kinCCosimulationIncrementationEnum
{
    kinC_INCREMENTATION_NONE,
    kinC_ALLOW_SUBCYCLING,
    kinC_LOCKSTEP
};

enum kinCCosimulationTimeMarksEnum
{
    kinC_TIMEMARKS_NONE,
    kinC_EXACT_TARGETS,
    kinC_LOOSE_COUPLING
};

enum kinCCosimulationCouplingEnum
{
    kinC_COUPLING_NONE,
    kinC_GAUSS_COUPLING,
    kinC_JACOBI_COUPLING
};

enum kinCCosimulationStepSizeEnum
{
    kinC_STEPSIZE_NONE,
    kinC_IMPORT_STEP_SIZE,
    kinC_EXPORT_STEP_SIZE,
    kinC_MAX_STEP_SIZE,
    kinC_MIN_STEP_SIZE,
    kinC_SPECIFY_STEP_SIZE
};

enum kinCCosimulationSchemeOptionsEnum
{
    kinC_SCHEMEOPTIONS_NONE,
    kinC_LEAD_ANALYSIS,
    kinC_LAG_ANALYSIS,
    kinC_SEND_PREDICTION,
    kinC_RECIEVE_PREDICTION
};

// Symbolic constants

typedef omuPrimEnum<kinCAnalysisTypeEnm, 1> kinCAnalysisTypeConst;
typedef omuPrimEnum<kinCAutoContactDefaultTypeEnm, 1> kinCAutoContactDefaultTypeConst;
typedef omuPrimEnum<kinCMeshedGeometrySearchTechniqueEnm, 1> kinCMeshedGeometrySearchTechniqueConst;

typedef omuPrimEnum<kinCModelEnm, 1> kinCModelConst;
typedef omuPrimEnum<kinCCategoryEnm, 1> kinCInteractionCategoryConst;
typedef omuPrimEnum<kinCClearanceTypeEnm, 1> kinCClearanceTypeConst;
typedef omuPrimEnum<kinCInitialClearanceEnm, 1> kinCInitialClearanceConst;
typedef omuPrimEnum<kinCComputedEnm, 1> kinCComputedConst;

typedef omuPrimEnum<kinCSlidingEnm, 1> kinCSlidingConst;
typedef omuPrimEnum<kinCSlaveTypeEnm, 1> kinCSlaveTypeConst;
typedef omuPrimEnum<kinCInterferenceTypeEnm, 1> kinCInterferenceTypeConst;
typedef omuPrimEnum<kinCInterferenceDirectionTypeEnm, 1> kinCInterferenceDirectionTypeConst;
typedef omuPrimEnum<kinCCavityRadiationBlockingEnm, 1> kinCCavityRadiationBlockingConst;
typedef omuPrimEnum<kinCDefinitionEnm, 1> kinCDefinitionConst;
typedef omuPrimEnum<kinCDistributionEnm, 1> kinCDistributionConst;
typedef omuPrimEnum<kinCMechanicalConstraintEnm, 1> kinCMechanicalConstraintConst;
typedef omuPrimEnum<kinCStdAdjustEnm, 1> kinCStdAdjustConst;
typedef omuPrimEnum<kinCDefaultOrValueEnm, 1>kinCDefaultOrValueConst;
typedef omuPrimEnum<kinCExplicitRegionTypeEnm, 1>kinCExplicitRegionTypeConst;
typedef omuPrimEnum<kinCConstrEnforcementEnm, 1> kinCConstrEnforcementConst;
typedef omuPrimEnum<kinCAcousticDefEnm, 1> kinCAcousticDefConst;
typedef omuPrimEnum<kinCTableTypeEnm, 1> kinCTableTypeConst;
typedef omuPrimEnum<kinCNonreflTypeEnm, 1> kinCNonreflTypeConst;
typedef omuPrimEnum<kinCIncidentDefEnm, 1> kinCIncidentDefConst;
typedef omuPrimEnum<kinCConstraintPositionEnm, 1> kinCConstraintPositionConst;
typedef omuPrimEnum<kinCContactTrackingEnm, 1> kinCContactTrackingConst;
typedef omuPrimEnum<kinCSupplementaryContactEnm, 1> kinCSupplementaryContactConst;
typedef omuPrimEnum<kinCSurfaceSmoothingEnm, 1> kinCSurfaceSmoothingConst;
typedef omuPrimEnum<kinCNodalDiameterEnm, 1> kinCNodalDiameterConst;
typedef omuPrimEnum<kinCCosimulationIncrementationEnum, 1> kinCCosimulationIncrementationConst;
typedef omuPrimEnum<kinCCosimulationTimeMarksEnum, 1> kinCCosimulationTimeMarksConst;
typedef omuPrimEnum<kinCCosimulationCouplingEnum, 1> kinCCosimulationCouplingConst;
typedef omuPrimEnum<kinCCosimulationStepSizeEnum, 1> kinCCosimulationStepSizeConst;
typedef omuPrimEnum<kinCCosimulationSchemeOptionsEnum, 1> kinCCosimulationSchemeOptionsConst;

#endif