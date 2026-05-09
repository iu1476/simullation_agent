// korCVariableData.h: interface for the korCVariableData class.
//
//////////////////////////////////////////////////////////////////////

#ifndef korCVariableData_h
#define korCVariableData_h

/* Begin local includes */
#include <korCLabels.h>
#include <korCOutputRequestSpec.h>
#include <korCOutputTypes.h>
#include <korCOutputKey.h>
#include <korCOutputDesc_gen.h>
/* End local includes */


typedef struct VariableData
{
	int varId;
	const char* name; // output string from users manual, e.g. E22
	OutputTypeEnm type;
	LocationEnm location; // Material point, Section, Element...
	const char* components; // all possible component names
	korCDescriptionEnum enmDescription;
	korCDescriptionEnum enmDescription2;
	korCOdbRequestLabelEnm descriptionId;
	int reqtest[3];
	int protest[3];
	int elemtest[3];
	int fieldPreselect[3];
	korCOutputRequestSpec::LabelEnm enmLabel;
	korCOutputRequestSpec::PrintEnm enmPrint;
	int attributes[3];
	korCComponentKey comptest;
} VariableData;

#endif // !defined(korCVariableData_h)