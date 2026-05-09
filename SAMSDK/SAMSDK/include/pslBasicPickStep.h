#ifndef pslBasicPickStep_h
#define pslBasicPickStep_h

//
// Begin Local Includes
#include <modCBasicStep.h>
#include <pslPickStep.h>



class pslBasicPickStep : public pslPickStep
{
public:
    pslBasicPickStep(const modCProcedure* proc, gdyEditor* e, int seqNum, bool pickOne = true);

    // Normally the pick step will be executed before the basic step, thereby
    // putting all basic step buttons, etc. on the right.  Use this to force
    // the pick step to execute _after_ the basic step.
    void ExecutePickstepLast(bool tf = true) { _psLast = tf; }
    void CallEndModeOnEmptyCommit(bool tf = true) { _endModeOnEmptyCommit = tf; }

    //
    // Duplication of interface to modCBasicStep.  
    // See that class for more info.
    //

    // Interface for toggle method
    void AddToggleMethod(const QString& stepName, int n, bool defState = false) {
        _basicStep.AddToggleMethod(stepName, n, defState);
    }
    void SetDefToggleState(int i, bool b) { _basicStep.SetDefToggleState(i, b); }
    bool GetToggleState(int i) const { return _basicStep.GetToggleState(i); }
    bool HasToggle() const { return _basicStep.HasToggle(); }
    void setToggleLabel(int i, const QString& s, const QString& a) { _basicStep.setToggleLabel(i, s, a); }
	void ToggleSuspend();
	void ToggleResume();

	void AddFloatMethod(double defaultValue,
		const QString& widgetAlias,
		double low = -DBL_MAX,
		double high = DBL_MAX,
		bool lowInclusive = true,
		bool highInclusive = true,
		bool blank = false
	) {
		_basicStep.AddFloatMethod(defaultValue, widgetAlias, low, high, lowInclusive, highInclusive, blank);
	}
	void SetFloatValue(double value) { _basicStep.SetFloatValue(value); }
	double GetFloatValue() { return _basicStep.GetFloatValue();}

	void AddIntegerMethod(double defaultValue,
		const QString& widgetAlias,
		double low = -DBL_MAX,
		double high = DBL_MAX,
		bool lowInclusive = true,
		bool highInclusive = true,
		bool blank = false
	) {
		_basicStep.AddIntegerMethod(defaultValue, widgetAlias, low, high, lowInclusive, highInclusive, blank);
	}
	void SetIntegerValue(double value) { _basicStep.SetIntegerValue(value); }
	int GetIntegerValue() { return _basicStep.GetIntegerValue(); }

    // Interface for combo method
    void AddComboMethod(const QString& stepName, int nEntries, const QString& alias, int defChoice = 0) {
        _basicStep.AddComboMethod(stepName, nEntries, alias, defChoice);
    }
    void SetComboString(int i, const QString& promptString, int comboIndex = 0) {
        _basicStep.SetComboString(i, promptString, comboIndex);
    }
    int GetComboChoice(int comboIndex = 0) const {
        return _basicStep.GetComboChoice(comboIndex);
    }
    bool HasCombo() const { return _basicStep.HasCombo(); }

    // Interface for choice method
    void AddChoiceMethod(const QString& s, int n, int def = 1, bool ovc = false) {
        _basicStep.AddChoiceMethod(s, n, def, ovc);
    }
    int GetActiveButton(int choiceIndex = 0) const {
        return _basicStep.GetActiveButton(choiceIndex);
    }
    bool HasChoiceButtons() const { return _basicStep.HasChoiceButtons(); }
    void SetChoiceLabel(int i, const QString& label, const QString& alias, int choiceIndex = 0) {
        _basicStep.setChoiceLabel(i, label, alias, choiceIndex);
    }

    // Interface for prompt method
    void AddPromptMethod(const QString& stepName, const QString& alias) {
        _basicStep.AddPromptMethod(stepName, alias);
    }
    void SetPromptString(const QString& promptString, int num = 0) {
        _basicStep.SetPromptString(promptString, num);
    }

    // Returns the last changed method type
    modCBasicStep::methodTypeEnm LastMethodType() const {
        return _basicStep.LastMethodType();
    }
    const QString& LastMethodName() const {
        return _basicStep.LastMethodName();
    }

    modCBasicStep::methodTypeEnm ValueChangedMethodType() const {
        return _basicStep.ValueChangedMethodType();
    }

    //
    // Standard step interface methods
    //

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
    modCBasicStep _basicStep; // 2088
};

#endif