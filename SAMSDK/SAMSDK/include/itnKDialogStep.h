/* -*- mode: c++ -*- */
#ifndef itnKDialogStep_h
#define itnKDialogStep_h

// File Name: itnKDialogStep.h
// 
// Description:
//     
//     step that will pop up a dialog box and retrieve the widget data as
//     an array of object pointers

//
// Begin Local Includes
//

#include <itnKSubProcedure.h>
#include <modCDialogStep.h>
#include <omuPrimTuple.h>

//
// Class definition
//

class itnKDialogStep : public modCDialogStep
{
public:
	itnKDialogStep(
		const QString&,
		const omuPrimTuple&,
		itnKSubProcedure* procedure,
		int sequence = 0
	);

	itnKDialogStep(
		const QString&,
		itnKSubProcedure* proc,
		int sequence = 0
	);

	~itnKDialogStep();

	virtual void Execute(const modCMethodFactory*, modCStepReceiver*);

private:
	itnKSubProcedure* procedure;
};

#endif  // #ifdef itnKDialogStep_h