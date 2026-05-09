/* -*- mode: c++ -*- */
#ifndef kprKDDAMStepIntObj_h
#define kprKDDAMStepIntObj_h

// Includes

// Begin Local Includes

#include <kprKAnalysisStepIntObj.h>

// Forward declarations 

class kprCDDAMStep;

// Class definition

class kprKDDAMStepIntObj : public kprKAnalysisStepIntObj
{
public:

	// Construct with mdb.model['name'].step['name'] context

	kprKDDAMStepIntObj(const basNewModelShortcut&, const kprKStepShortcut&);
	~kprKDDAMStepIntObj();
	virtual omuPrimitive* Copy() const;

	// Method functions

	omuPrimitive* SetParameters(omuArguments& args);

	// member functions

	omuPrimitive* GetPlatForm();
	omuPrimitive* GetMounting();
	omuPrimitive* GetDeformation();
	omuPrimitive* GetAttackDirection();
	omuPrimitive* GetExcitations();
	omuPrimitive* GetSummations();
	omuPrimitive* GetSolutionMethod();
	omuPrimitive* GetDireX();
	omuPrimitive* GetDireY();
	omuPrimitive* GetDireZ();
	omuPrimitive* GetScaleFactor();
	omuPrimitive* GetMinIndividual();
	omuPrimitive* GetMinCumulative();
	omuPrimitive* GetDamping();
	omuPrimitive* GetCutOffFrequency();


	static const char* TypeName();

private:

	const kprCDDAMStep& ConstGetFrequencyStep() const;

	static omuInterfaceObj::methodTable methods[2];
	static omuInterfaceObj::memberTable members[23];
};
#endif  // #ifdef kprK_FrequencyStepIntObj_h