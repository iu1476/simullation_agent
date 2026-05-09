/*   -*- mode: c++ -*-   */
#ifndef korCTypeTable_h
#define korCTypeTable_h

// Begin local includes

#include <typTypeTables.h>
#include <typArchitecture.h>
#include <korCFacilityTag.h>

extern typArchCompEntry korCArchEntry();


// The following macros were extracted from the hand-coded korCTypeTable.txt

#define TYP_TIX_korCRestart            ((TYP_FAC_korC << 16) | 0x1)
#define TYP_TIX_korCStandardRestart            ((TYP_FAC_korC << 16) | 0x2)
#define TYP_TIX_korCExplicitRestart            ((TYP_FAC_korC << 16) | 0x3)
#define TYP_TIX_korCDiagnosticPrint		((TYP_FAC_korC << 16) | 0x4)
#define TYP_TIX_korCStandardDiagnosticPrint            ((TYP_FAC_korC << 16) | 0x5)
#define TYP_TIX_korCExplicitDiagnosticPrint		((TYP_FAC_korC << 16) | 0x6)
#define TYP_TIX_korCPerturbationDiagnosticPrint		((TYP_FAC_korC << 16) | 0x7)
#define TYP_TIX_korCOdbChannel         ((TYP_FAC_korC << 16) | 0x8)
#define TYP_TIX_korCOdbRequest         ((TYP_FAC_korC << 16) | 0x9)
#define TYP_TIX_korCMonitor		((TYP_FAC_korC << 16) | 0xa)
#define TYP_TIX_korCStandardMonitor		((TYP_FAC_korC << 16) | 0xb)
#define TYP_TIX_korCExplicitMonitor		((TYP_FAC_korC << 16) | 0xc)
#define TYP_TIX_korCContactControls		((TYP_FAC_korC << 16) | 0xd)
#define TYP_TIX_korCStandardContactControls		((TYP_FAC_korC << 16) | 0xe)
#define TYP_TIX_korCExplicitContactControls		((TYP_FAC_korC << 16) | 0xf)
#define TYP_TIX_korCListContactControls             ((TYP_FAC_korC << 16) | 0x10)
#define TYP_TIX_korCOutput             ((TYP_FAC_korC << 16) | 0x11)
#define TYP_TIX_korCOutputState             ((TYP_FAC_korC << 16) | 0x12)
#define TYP_TIX_korCFieldOutput             ((TYP_FAC_korC << 16) | 0x13)
#define TYP_TIX_korCFieldOutputState             ((TYP_FAC_korC << 16) | 0x14)
#define TYP_TIX_korCHistoryOutput             ((TYP_FAC_korC << 16) | 0x15)
#define TYP_TIX_korCHistoryOutputState             ((TYP_FAC_korC << 16) | 0x16)
#define TYP_TIX_korCStateQuad             ((TYP_FAC_korC << 16) | 0x17)
#define TYP_TIX_korCFieldContainer             ((TYP_FAC_korC << 16) | 0x18)
#define TYP_TIX_korCHistoryContainer             ((TYP_FAC_korC << 16) | 0x19)
#define TYP_TIX_korCVariablesType             ((TYP_FAC_korC << 16) | 0x1a)
#define TYP_TIX_korCControls             ((TYP_FAC_korC << 16) | 0x1b)
#define TYP_TIX_korCInactiveControls             ((TYP_FAC_korC << 16) | 0x1c)
#define TYP_TIX_korCPrimaryControls             ((TYP_FAC_korC << 16) | 0x1d)
#define TYP_TIX_korCTypicalControls             ((TYP_FAC_korC << 16) | 0x1e)
#define TYP_TIX_korCCTDControls             ((TYP_FAC_korC << 16) | 0x1f)
#define TYP_TIX_korCPoreControls            ((TYP_FAC_korC << 16) | 0x20)
#define TYP_TIX_korCMassDiffusionControls   ((TYP_FAC_korC << 16) | 0x21)
#define TYP_TIX_korCHeatTransferControls    ((TYP_FAC_korC << 16) | 0x22)
#define TYP_TIX_korCCTEControls             ((TYP_FAC_korC << 16) | 0x23)
#define TYP_TIX_korCType             ((TYP_FAC_korC << 16) | 0x24)
#define TYP_TIX_korCElectricalControls            ((TYP_FAC_korC << 16) | 0x25)
#define TYP_TIX_korCFieldOutputIMPLSC  ((TYP_FAC_korC << 16) | 0x26)
#define TYP_TIX_korCFieldOutputShortcut  ((TYP_FAC_korC << 16) | 0x27)
#define TYP_TIX_korCFieldOutputInFieldOutputContainerShortcut  ((TYP_FAC_korC << 16) | 0x28)
#define TYP_TIX_korCHistoryOutputIMPLSC  ((TYP_FAC_korC << 16) | 0x29)
#define TYP_TIX_korCHistoryOutputShortcut  ((TYP_FAC_korC << 16) | 0x2a)
#define TYP_TIX_korCHistoryOutputInHistoryOutputContainerShortcut  ((TYP_FAC_korC << 16) | 0x2b)
#define TYP_TIX_korCFieldContainerIMPLSC  ((TYP_FAC_korC << 16) | 0x2c)
#define TYP_TIX_korCFieldContainerShortcut  ((TYP_FAC_korC << 16) | 0x2d)
#define TYP_TIX_korCHistoryContainerIMPLSC  ((TYP_FAC_korC << 16) | 0x2e)
#define TYP_TIX_korCHistoryContainerShortcut  ((TYP_FAC_korC << 16) | 0x2f)
#define TYP_TIX_korCFieldContainerInModelShortcut  ((TYP_FAC_korC << 16) | 0x30)
#define TYP_TIX_korCHistoryContainerInModelShortcut  ((TYP_FAC_korC << 16) | 0x31)
#define TYP_TIX_korCFieldWrapper             ((TYP_FAC_korC << 16) | 0x32)
#define TYP_TIX_korCHistoryWrapper             ((TYP_FAC_korC << 16) | 0x33)
#define TYP_TIX_korCIntegratedOutputSection		((TYP_FAC_korC << 16) | 0x34)
#define TYP_TIX_korCIntegratedOutputSectionCont          ((TYP_FAC_korC << 16) | 0x35)
#define TYP_TIX_korCIntegratedOutputSectionIMPLSC        ((TYP_FAC_korC << 16) | 0x36)
#define TYP_TIX_korCIntegratedOutputSectionShortcut      ((TYP_FAC_korC << 16) | 0x37)
#define TYP_TIX_korCIntegratedOutputSectionInIntegratedOutputSectionContShortcut  ((TYP_FAC_korC << 16) | 0x38)
#define TYP_TIX_korCIntegratedOutputSectionContIMPLSC    ((TYP_FAC_korC << 16) | 0x39)
#define TYP_TIX_korCIntegratedOutputSectionContShortcut  ((TYP_FAC_korC << 16) | 0x3a)
#define TYP_TIX_korCIntegratedOutputSectionContInModelShortcut  ((TYP_FAC_korC << 16) | 0x3b)
#define TYP_TIX_korCIntegratedOutputSectionWrapper                 ((TYP_FAC_korC << 16) | 0x3c)

#endif