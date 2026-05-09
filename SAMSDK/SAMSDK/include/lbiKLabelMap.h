/* -*- mode: c++ -*- */
#ifndef lbiKLabelMap_h
#define lbiKLabelMap_h

//
// System includes
//

//
// Begin local includes
//
#include <QString>

//
// Forward Declarations
//

enum lbiKLabelEnm
{
    lbiK_NO_ERRORS,
    lbiK_ERROR_MIXED_DIMENSIONS_1,
    lbiK_ERROR_MIXED_DIMENSIONS_2,
    lbiK_ERROR_MIXED_DIMENSIONS_3,
    lbiK_ERROR_MIXED_DIMENSIONS_4,
    lbiK_ERROR_MIXED_DIMENSIONS_5,
    lbiK_ERROR_MIXED_SPACE,
    lbiK_ERROR_SURFACE_NOT_INTERIOR,
    lbiK_ERROR_AXIS_NOT_REQUIRED,
    lbiK_ERROR_DATUM_NOT_REQUIRED,
    lbiK_ERROR_INVALID_REGION_FOR_GRAVITY,
    lbiK_ERROR_INVALID_REGION_FOR_PRESSURE,
    lbiK_ERROR_INVALID_REGION_FOR_SURFACE_TRACTION,
    lbiK_ERROR_INVALID_REGION_FOR_SHELL_EDGE_LOAD,
    lbiK_ERROR_INVALID_REGION_FOR_LINELOAD,
    lbiK_ERROR_INVALID_REGION_FOR_PIPEPRESSURE,
    lbiK_ERROR_NO_PARTS_IN_ASSY,
    lbiK_ERROR_LOAD_INACTIVE_IN_STEP,
    lbiK_ERROR_LOAD_SUPPRESSED,
    lbiK_ERROR_REGION_MODIFIED_1,
    lbiK_ERROR_REGION_MODIFIED_2,
    lbiK_ERROR_BOLT_LOAD_AXIS_MODIFIED,
    lbiK_ERROR_LINEAR_PERT_STEP,
    lbiK_ERROR_INITIAL_STEP,
    lbiK_ERROR_ANNEAL_STEP,
    lbiK_ERROR_AXIS_POINT_NOT_REQUIRED,
    lbiK_ERROR_DIRECTION_VECTOR_NOT_REQUIRED,
    lbiK_ERROR_MIXED_DIMS_FOR_TEMP_BC,
    lbiK_ERROR_MIXED_PARENTS_FOR_TEMP_BC,
    lbiK_ERROR_MIXED_DIMS_FOR_BC,
    lbiK_ERROR_NYI,
    lbiK_ERROR_REGION_NYI,
    lbiK_ERROR_PROCEDURE_NYI,
    lbiK_ERROR_NO_CONNECTORS_LOADS,
    lbiK_ERROR_NO_CONNECTORS_BCS,
    lbiK_ERROR_NO_CONNECTORS_OF_TYPE_LOADS,
    lbiK_ERROR_NO_CONNECTORS_OF_TYPE_BCS,

    lbiK_ERROR_BC_REGION_MODIFIED_1,
    lbiK_ERROR_BC_REGION_MODIFIED_2,
    lbiK_ERROR_BC_ANNEAL_STEP,
    lbiK_ERROR_BC_NOT_ACTIVE,
    lbiK_ERROR_BC_SUPPRESSED,
    lbiK_ERROR_BC_NO_EDIT_TYPEBC,

    lbiK_NO_WARNINGS,
    lbiK_WARNING_REGION_MODIFIED_1,
    lbiK_WARNING_REGION_MODIFIED_2,
    lbiK_WARNING_BOLT_LOAD_AXIS_MODIFIED,
    lbiK_WARNING_DATUM_REQUIRED,
    lbiK_WARNING_BC_REGION_MODIFIED_1,
    lbiK_WARNING_BC_REGION_MODIFIED_2,
    lbiK_WARNING_DISJOINT_REGION,

    lbiK_ERROR_FIELD_NOT_ACTIVE,
    lbiK_ERROR_FIELD_SUPPRESSED,
    lbiK_ERROR_UNASSIGNED_WIRE,
    lbiK_ERROR_ASGMNT_DELETED,
    lbiK_WARNING_ASGMNT_DELETED,
    lbiK_BC_ERROR_ASGMNT_DELETED,
    lbiK_BC_WARNING_ASGMNT_DELETED,
    lbiK_ERROR_NO_CORMS_SINGLE,
    lbiK_ERROR_NO_CORMS_MULTIPLE,
    lbiK_ERROR_NO_CONN_PROPERTY,

    lbiK_ERROR_UNSPECIFIED_ASSERT_LOAD,
    lbiK_ERROR_UNSPECIFIED_ASSERT_BC,
    lbiK_ERROR_UNSPECIFIED_ASSERT_FIELD,
    lbiK_ERROR_INVALID_REGION_FOR_ROTATIONAL_BODY_FORCE,
    lbiK_ERROR_INVALID_REGION_FOR_CORIOLIS_FORCE,
    lbiK_ERROR_INVALID_REGION_FOR_SUBSTRACTURE_FORCE
};

class lbiKLabelMap
{
public:
    static QString LabelString(lbiKLabelEnm id);
};


enum lbiKProcedureSteps
{
    lbiK_AxisSelectStepSeqNo,
    lbiK_BackupStepSeqNo,
    lbiK_BoltLoadRegionStepSeqNo,
    lbiK_CreateStepSeqNo,
    lbiK_CsysStepSeqNo,
    lbiK_EditAxisStepSeqNo,
    lbiK_EditRegionStepSeqNo,
    lbiK_EditorStepSeqNo,
    lbiK_EndModeStepSeqNo,
    lbiK_EndMasterStepSeqNo,
    lbiK_InstanceStepSeqNo,
    lbiK_Point1SelectionStepSeqNo,
    lbiK_Point2SelectionStepSeqNo,
    lbiK_RegionStepSeqNo,
    lbiK_RegionWarningStepSeqNo,
    lbiK_AxisWarningStepSeqNo,
    lbiK_DisjointWarningStepSeqNo,
    lbiK_LocalCoordinatesStepSeqNo,
    lbiK_VectorPt1StepSeqNo,
    lbiK_VectorPt2StepSeqNo,
    lbiK_KeyinPt1StepSeqNo,
    lbiK_KeyinPt2StepSeqNo,

    lbiK_AnnealErrorStep_ERROR_No, // All these for FIELDS ONLY....FIX sometime...
    lbiK_NYIErrorStep_ERROR_No,
    lbiK_RegionStep_ERROR_No,
    lbiK_LinearError_ERROR_No,
    lbiK_RegionError_ERROR_No,
    lbiK_StatusErrorStep_ERROR_No,
    lbiK_SuppressedErrorStep_ERROR_No,
    lbiK_InitialStateErrorStepSeqNo,
    lbiK_InitialStateInstanceErrorStepSeqNo,
    lbiK_RefPointStepSeqNo,
    lbiK_MatAsgmtErrorStepSeqNo,
    lbiK_MatAsgmtInstanceErrorStepSeqNo,
    lbiK_MatAsgmtRegionErrorStepSeqNo,
    lbiK_UnspecifiedFieldErrorStepSeqNo
};

#endif // #ifndef lbiK_LabelMap_h
