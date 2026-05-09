/*   -*- mode: c++ -*-   */
#ifndef mdlPropagationStatus_h
#define mdlPropagationStatus_h

// Includes

// Begin local includes

#include <cowList.h>
#include <omuPrimEnum.h>
// Forward declarations

// Propagation status enum

enum mdlPropagationStatusEnm
{
    mdl_NOT_YET_ACTIVE,
    mdl_CREATED,
    mdl_PROPAGATED,
    mdl_MODIFIED,
    mdl_DEACTIVATED,
    mdl_NO_LONGER_ACTIVE,
    mdl_TYPE_NOT_APPLICABLE,
    mdl_INSTANCE_NOT_APPLICABLE,
    mdl_BUILT_INTO_BASE_STATE,
    mdl_PROPAGATED_FROM_BASE_STATE,
    mdl_MODIFIED_FROM_BASE_STATE,
    mdl_DEACTIVATED_FROM_BASE_STATE,
    mdl_BUILT_INTO_MODES,
    mdl_COMPUTED,
    mdl_PROPAGATED_FROM_COMPUTED,
    mdl_RESET_TO_INITIAL,
    mdl_PROPAGATED_FROM_FREQUENCY
};

COWLIST_ITER_DECL(mdlPropagationStatusEnm, mdlListPropagationStatusEnm);

typedef omuPrimEnum<mdlPropagationStatusEnm, 1> mdlPropagationStatusConst;


// Returns true for those statuses that are considered deactivated statuses
bool mdlDeactivatedPropagationStatus(mdlPropagationStatusEnm status);

// Returns true for those statuses that are considered active statuses
bool mdlActivePropagationStatus(mdlPropagationStatusEnm status);

// Returns true for statuses thatr belong to General Analysis Steps
bool mdlGeneralAnalysisStatus(mdlPropagationStatusEnm status);

#endif /* mdl_propagationStatus_h */
