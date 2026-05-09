/* -*- mode: c++ -*- */
#ifndef modCWarningStep_h
#define modCWarningStep_h

#include <modCDialogStep.h>
//
// Forward Declarations.
//
class modCProcedure;
//
// Class definition
//
class modCWarningStep : public modCDialogStep
{
public:
	// ctor that takes error message and does not have cancel button (most common use case)
	modCWarningStep(
		modCProcedure*,
		const QString&,
		const QString&,
		int);

	// ctor that takes error message and has cancel button 
	modCWarningStep(
		modCProcedure*,
		const QString&,
		const QString&,
		bool needCancel,
		int);

	// ctor that takes error message and can have cancel button and assigns different default button
	modCWarningStep(
		modCProcedure*,
		const QString&,
		const QString&,
		bool needCancel,
		int defButton,
		int);

	~modCWarningStep();

	virtual void Execute(const modCMethodFactory*, modCStepReceiver*);
	virtual void Suspend();
	virtual void Cancel();
	virtual void Resume();

	// Redefine done so it can check what method is done
	virtual void Done(modCMethod*);

	bool GetOk();

protected:
	modCProcedure* procedure;
};

#endif  // #ifdef modCWarningStep_h