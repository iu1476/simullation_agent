#ifndef pslBasicCreateElementPickStep_h
#define pslBasicCreateElementPickStep_h

//
// Begin Local Includes
#include <modCBasicStep.h>
#include <pslBasicPickStep.h>

class pslBasicCreateElementPickStep : public pslBasicPickStep
{
public:
	pslBasicCreateElementPickStep(const modCProcedure* proc, gdyEditor* e, int seqNum, bool ToggleState=false,bool pickOne = true);

	// Normally the pick step will be executed before the basic step, thereby
	// putting all basic step buttons, etc. on the right.  Use this to force
	// the pick step to execute _after_ the basic step.
	void ExecutePickstepLast(bool tf = true) { _psLast = tf; }
	void CallEndModeOnEmptyCommit(bool tf = true) { _endModeOnEmptyCommit = tf; }

	//// Interface for toggle method
	//void AddToggleMethod(const QString& stepName, int n, bool defState = false) {
	//	PickStep.AddToggleMethod(stepName, n, defState);
	//}
	//void SetDefToggleState(int i, bool b) { PickStep.SetDefToggleState(i, b); }
	//bool GetToggleState(int i) const { return PickStep.GetToggleState(i); }
	//bool HasToggle() const { return PickStep.HasToggle(); }
	//void setToggleLabel(int i, const QString& s, const QString& a) { PickStep.setToggleLabel(i, s, a); }

	//// Interface for combo method
	//void AddComboMethod(const QString& stepName, int nEntries, const QString& alias, int defChoice = 0) {
	//	PickStep.AddComboMethod(stepName, nEntries, alias, defChoice);
	//}
	//void SetComboString(int i, const QString& promptString, int comboIndex = 0) {
	//	PickStep.SetComboString(i, promptString, comboIndex);
	//}
	//int GetComboChoice(int comboIndex = 0) const {
	//	return PickStep.GetComboChoice(comboIndex);
	//}
	//bool HasCombo() const { return PickStep.HasCombo(); }

	void deleteToggleMethod();

	virtual void Execute(const modCMethodFactory*, modCStepReceiver*);
	virtual void Cancel();
	virtual void Suspend();
	virtual void Resume();

	virtual void Done(modCMethod* method);
	virtual void ValueChanged(modCMethod* method);

protected:
	bool _psLast;  // 2072 Indicates if pick step is executed last
	bool _endModeOnEmptyCommit; // 2073 DJS May-03. Step is calling EndMode on an empty commit.
	//             Provide option to call Done instead so that
	//             proc can handle Done.
private:
	modCStepReceiver* _myStepReceiver; // 2080, 260
	pslBasicPickStep* PickStep;

};

#endif