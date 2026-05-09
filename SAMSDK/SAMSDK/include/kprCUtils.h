/* -*- mode: c++ -*- */
#ifndef kprCUtils_h
#define kprCUtils_h

// Includes

// Begin local includes
#include <cowListInt.h>
#include <cowListString.h>
#include <omuPrimEnum.h>

enum kprCSuppressionEnm
{
	kprC_RESUMED = 0,
	kprC_SUPPRESSED_ATTRIBUTE,
	kprC_SUPPRESSED_STEP,
	kprC_SUPPRESSED_BOTH
};

typedef omuPrimEnum<kprCSuppressionEnm, 1> kprCSuppressionConst;

cowListString kprCGetMechanicalAdptMeshConsTypesforStep(int procType);
cowListString kprCGetOtherAdptMeshConsTypesforStep(int procType);

bool kprCIsValidAdptMeshConsTypeforStep(int loadType, int procType);

QString kprCInitialStepName();

// Convenience functions to manage suppression values
// for propagating attributes
void kprCSuppressPropagatingAttribute(bool fromStepSuppression,
	kprCSuppressionEnm& suppressionState,
	bool allowStepFlagReset); // used by step replacement to clear the BOTH value
void kprCResumePropagatingAttribute(bool fromStepResume,
	kprCSuppressionEnm& suppressionState);

#endif /*kprC_utils_h*/

