/* -*- mode: c++ -*- */
#ifndef kloCUtils_h
#define kloCUtils_h

//
// Begin local includes
//
#include <typTypeTag.h>
#include <cowListString.h>

//
// Forward declarations
//

//
// Functions
//

cowListString kloCGetMechanicalLoadTypesforStep(int procType );
cowListString kloCGetThermalLoadTypesforStep(int procType );
cowListString kloCGetFluidLoadTypesforStep(int procType );
cowListString kloCGetElectricalLoadTypesforStep(int procType );
cowListString kloCGetMassDiffusionLoadTypesforStep(int procType );
cowListString kloCGetAcousticLoadTypesforStep(int procType );
cowListString kloCGetOtherLoadTypesforStep(int procType );

bool kloCIsValidLoadTypeforStep(int loadType, int procType);

#endif  // #ifdef kloC_utils_h
