#ifndef edtKEditMeshBasicStep_h
#define edtKEditMeshBasicStep_h

#include <modCStepReceiver.h>
#include <modCStep.h>
#include <omuPrimTuple.h>
#include <rgnCRegionType.h>

class modCProcedure;
class modCDialogStep;
class modCMethodFactory;
class rgnKSelectRegionStep;

class edtKEditMeshBasicStep : public modCStep, public modCStepReceiver
{
public:
	edtKEditMeshBasicStep(
		modCProcedure* proc,
		rgnCRegionTypeEnum en,
		int sequence, 
		const QString& formName
	);
	virtual ~edtKEditMeshBasicStep();

public:

	virtual void Execute(const modCMethodFactory*, modCStepReceiver*);
	virtual void Cancel();
	virtual void Suspend();
	virtual void Resume();
	virtual void Done(modCMethod*);

public:
	virtual void StepTerminated(const modCStep&);
	virtual void StepValueChanged(const modCStep&);
	virtual void StepAbort(const modCStep&);

	//Mthds to suspend and restore the prompt option button in the prompt area
	virtual bool ValidateInput();
	virtual void SuspendOption();
	virtual void ResumeOption();

	//Mthd to end the mode successfully 
	virtual void EndMode();

	//Mthd to check first step
	virtual bool FirstStep(const modCStep&);

public:
	virtual modCDialogStep* GetParameterDialogStep() const { return paramDialogStep; }
	virtual rgnKSelectRegionStep* GetSelectRegionStep() const { return selectRgnStep; }

public:
	void ResetPickStep(rgnCRegionTypeEnum en);
	void SetInitialParameters(omuPrimTuple value);

private:
	modCDialogStep* paramDialogStep;
	rgnKSelectRegionStep* selectRgnStep;
	rgnCRegionTypeEnum pick_enum;
	modCProcedure* proc;
	const modCMethodFactory* factory;
};

#endif