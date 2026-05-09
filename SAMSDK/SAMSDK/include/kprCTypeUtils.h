/* -*- mode: c++ -*- */
#ifndef kprCTypeUtils_h
#define kprCTypeUtils_h

// Begin local includes
#include <kprCStep.h>
#include <kprCStepNameProcedurePair.h>
#include <omuPrimEnum.h>
#include <typTypeTag.h>

enum kprCAnalysisProductEnm 
{ 
    kprC_STANDARD_ANALYSIS, 
    kprC_EXPLICIT_ANALYSIS,
    kprC_FLOW_ANALYSIS, 
    kprC_UNDEFINED_ANALYSIS
};

enum kprCTurbulenceModelEnm { TURB_NONE, SPALART, KEPS_RNG, VMS };
enum kprCEnergyEquationEnm { ENERGY_NONE, TEMPERATURE };

typedef omuPrimEnum<kprCEnergyEquationEnm,1> kprCFlowStepEnergyEquationConst;
typedef omuPrimEnum<kprCTurbulenceModelEnm,1> kprCFlowStepTurbulenceModelConst;
typedef omuPrimEnum<kprCAnalysisProductEnm,1> kprCAnalysisProductConst;


bool kprCIsExplicit(typTypeTag);
bool kprCIsFlow(typTypeTag);
bool kprCIsFrequencyBuckle(typTypeTag);
bool kprCIsImplicitModal(typTypeTag);
/* todo
bool kprCIsCoupledStep(typTypeTag);
bool kprCHasRotationControls(typTypeTag);
bool kprCHasDisplacementControls(typTypeTag);
bool kprCHasHydrostaticControls(typTypeTag);
bool kprCHasTemperatureControls(typTypeTag);
bool kprCHasPoreControls(typTypeTag);
bool kprCHasConcentrationControls(typTypeTag);
bool kprCHasElectricalControls(typTypeTag);
*/
bool kprCLoadCaseIsAllowed(typTypeTag type);

/* todo
bool kprCTimeIntervalIsAllowed(typTypeTag type);
bool kprCTimePointIsAllowed(typTypeTag type, bool isField);
bool kprCOutputFrequencyIsAllowed(typTypeTag type, bool isField);
*/
bool kprCModesIsAllowed(typTypeTag type);
/*
bool kprCNumberIntervalIsAllowed(typTypeTag type);
bool kprCNumberIntervalIsAllowed(const kprCStep& step );
bool kprCNumberIntervalConsistency(const kprCStep& step );

// If field/history are not applicable, pass isField==true
bool kprCTimeMarksIsAllowed(typTypeTag type, bool isField);
bool kprCTimeMarksIsAllowed(const kprCStep&, bool isField );
bool kprCTimeMarksConsistency(const kprCStep&, bool isField );

kprCAnalysisProductEnm kprCAnalysisProduct(const kprCStepNameProcedurePairList& pairs);
typTypeTag kprCFirstGeneralAnalysisType(const kprCStepNameProcedurePairList& pairs);
*/
#endif /*kprCtypeUtils_h*/

