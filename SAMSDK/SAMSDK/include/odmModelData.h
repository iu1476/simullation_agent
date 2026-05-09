#ifndef odmModelData_h
#define odmModelData_h

#include <odiCStepFrameDesc.h>
#include <rgnCSetData.h>

class odmModel;

class odmModelData
{
public:
	odmModelData(const odmModel*);
	~odmModelData();

public:
	odiCStepFrameDescList m_StepFramDescList; // 0
	rgnCSetData m_setData; // 32
	bool m_isStepDataBuilded; // 224
	bool m_isSectionDataBuilded; // 225
	bool m_unknown; // 226

	const odmModel* m_model; // 464, 58
};

#endif