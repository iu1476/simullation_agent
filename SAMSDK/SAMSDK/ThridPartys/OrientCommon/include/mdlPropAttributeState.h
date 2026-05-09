/*   -*- mode: c++ -*-   */
#ifndef mdlPropAttributeState_h
#define mdlPropAttributeState_h

// Includes

// Begin local includes

#include <omuPrimEnum.h>

enum mdlPropAttributeStateEnm
{
    mdl_UNSET_ATT,
    mdl_MODIFIED_ATT,
    mdl_PROPAGATED_ATT,
    mdl_MODIF_CONDITION_ATT, //toggle off a togglable att, ex: bc's dofs
    mdl_NOT_APPLICABLE_ATT,
    mdl_INVALID_ATT,
    mdl_ABSOLUTE_DEFAULT_ATT,
    mdl_COMPUTED_DEFAULT_ATT
};

typedef omuPrimEnum<mdlPropAttributeStateEnm, 1> mdlPropAttributeStateConst;

#endif