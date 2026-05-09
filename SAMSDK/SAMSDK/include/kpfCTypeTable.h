/*   -*- mode: c++ -*-   */
#ifndef kpfCTypeTable_h
#define kpfCTypeTable_h

// Begin local includes

#include <typTypeTables.h>
#include <typArchitecture.h>
#include <kpfCFacilityTag.h>

extern typArchCompEntry kpfCArchEntry();


// The following macros were extracted from the hand-coded kpfCTypeTable.txt

// generic
#define TYP_TIX_kpfCFieldContainer              ((TYP_FAC_kpfC << 16) | 0x1)
#define TYP_TIX_kpfCFieldState                  ((TYP_FAC_kpfC << 16) | 0x2)
#define TYP_TIX_kpfCStateQuad                   ((TYP_FAC_kpfC << 16) | 0x3)
#define TYP_TIX_kpfCField                       ((TYP_FAC_kpfC << 16) | 0x4)

//#define TYP_TIX_kpfCDistributedState            ((TYP_FAC_kpfC << 16) | 0x5)
//#define TYP_TIX_kpfCDistributed                 ((TYP_FAC_kpfC << 16) | 0x6)
#define TYP_TIX_kpfCTemperatureState            ((TYP_FAC_kpfC << 16) | 0x7)
#define TYP_TIX_kpfCTemperature                 ((TYP_FAC_kpfC << 16) | 0x8)
#define TYP_TIX_kpfCPressureStressState         ((TYP_FAC_kpfC << 16) | 0x9)
#define TYP_TIX_kpfCPressureStress              ((TYP_FAC_kpfC << 16) | 0xa)

#define TYP_TIX_kpfCFromFileState               ((TYP_FAC_kpfC << 16) | 0xb)
#define TYP_TIX_kpfCGeneralFieldBaseState       ((TYP_FAC_kpfC << 16) | 0xc)
#define TYP_TIX_kpfCGeneralFieldBase            ((TYP_FAC_kpfC << 16) | 0xd)

#define TYP_TIX_kpfCArrayOfPropDouble           ((TYP_FAC_kpfC << 16) | 0xe)

#define TYP_TIX_kpfCVectorState                 ((TYP_FAC_kpfC << 16) | 0xf)
#define TYP_TIX_kpfCScalar                      ((TYP_FAC_kpfC << 16) | 0x10)
#define TYP_TIX_kpfC1DLinearDistrib             ((TYP_FAC_kpfC << 16) | 0x11)

#define TYP_TIX_kpfCMassFlowRateState           ((TYP_FAC_kpfC << 16) | 0x12)
#define TYP_TIX_kpfCMassFlowRate                ((TYP_FAC_kpfC << 16) | 0x13)
#define TYP_TIX_kpfCGeneralFieldState           ((TYP_FAC_kpfC << 16) | 0x14)
#define TYP_TIX_kpfCGeneralField                ((TYP_FAC_kpfC << 16) | 0x15)
#define TYP_TIX_kpfCVelocity                    ((TYP_FAC_kpfC << 16) | 0x16)
//#define TYP_TIX_kpfCRotationalVelocity        ((TYP_FAC_kpfC << 16) | 0x17)
#define TYP_TIX_kpfCInitialStepState            ((TYP_FAC_kpfC << 16) | 0x18)
#define TYP_TIX_kpfCStressTensor                ((TYP_FAC_kpfC << 16) | 0x19)
#define TYP_TIX_kpfCStress                      ((TYP_FAC_kpfC << 16) | 0x1a)
#define TYP_TIX_kpfCVoidsRatio                  ((TYP_FAC_kpfC << 16) | 0x1b)
#define TYP_TIX_kpfCRelativeDensity             ((TYP_FAC_kpfC << 16) | 0x1c)
#define TYP_TIX_kpfCSaturation                  ((TYP_FAC_kpfC << 16) | 0x1d)
#define TYP_TIX_kpfCConcentration               ((TYP_FAC_kpfC << 16) | 0x1e)
#define TYP_TIX_kpfCHardening                   ((TYP_FAC_kpfC << 16) | 0x1f)
#define TYP_TIX_kpfCPorePressure                ((TYP_FAC_kpfC << 16) | 0x20)
#define TYP_TIX_kpfCSDV                         ((TYP_FAC_kpfC << 16) | 0x21)
#define TYP_TIX_kpfCFieldIMPLSC                 ((TYP_FAC_kpfC << 16) | 0x22)
#define TYP_TIX_kpfCFieldShortcut               ((TYP_FAC_kpfC << 16) | 0x23)
#define TYP_TIX_kpfCFieldInFieldContainerShortcut  ((TYP_FAC_kpfC << 16) | 0x24)
#define TYP_TIX_kpfCFieldContainerIMPLSC        ((TYP_FAC_kpfC << 16) | 0x25)
#define TYP_TIX_kpfCFieldContainerShortcut      ((TYP_FAC_kpfC << 16) | 0x26)
#define TYP_TIX_kpfCStressTensorIMPLSC          ((TYP_FAC_kpfC << 16) | 0x27)
#define TYP_TIX_kpfCStressTensorShortcut        ((TYP_FAC_kpfC << 16) | 0x28)
#define TYP_TIX_kpfCStressTensorInStressShortcut  ((TYP_FAC_kpfC << 16) | 0x29)
#define TYP_TIX_kpfCStressTensorInHardeningShortcut  ((TYP_FAC_kpfC << 16) | 0x2a)
#define TYP_TIX_kpfCFieldContainerInModelShortcut    ((TYP_FAC_kpfC << 16) | 0x2b)
#define TYP_TIX_kpfCFCWrapper                   ((TYP_FAC_kpfC << 16) | 0x2c)
#define TYP_TIX_kpfCInitialState                ((TYP_FAC_kpfC << 16) | 0x2d)
#define TYP_TIX_kpfCInitialStateState           ((TYP_FAC_kpfC << 16) | 0x2e)
#define TYP_TIX_kpfCInterpolate                 ((TYP_FAC_kpfC << 16) | 0x2f)
#define TYP_TIX_kpfCIMARegion                   ((TYP_FAC_kpfC << 16) | 0x30)
#define TYP_TIX_kpfCIMARegionList               ((TYP_FAC_kpfC << 16) | 0x31)
#define TYP_TIX_kpfCMaterialAssignment          ((TYP_FAC_kpfC << 16) | 0x32)
#define TYP_TIX_kpfCIMAField                    ((TYP_FAC_kpfC << 16) | 0x33)
#define TYP_TIX_kpfCIMAFieldList                ((TYP_FAC_kpfC << 16) | 0x34)
#define TYP_TIX_kpfCFluidVelocity               ((TYP_FAC_kpfC << 16) | 0x35)
#define TYP_TIX_kpfCFluidTurbulence             ((TYP_FAC_kpfC << 16) | 0x36)
#define TYP_TIX_kpfCFluidThermalEnergy          ((TYP_FAC_kpfC << 16) | 0x37)
#define TYP_TIX_kpfCFluidDensity                ((TYP_FAC_kpfC << 16) | 0x38)

#endif
