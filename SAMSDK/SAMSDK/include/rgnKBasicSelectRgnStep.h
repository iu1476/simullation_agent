#ifndef rgnKBasicSelectRgnStep_h
#define rgnKBasicSelectRgnStep_h

//
// Begin Local Includes
#include <modCBasicStep.h>
#include <rgnKSelectRegionStep.h>

class rgnKBasicSelectRgnStep : public rgnKSelectRegionStep
{
public:

    // Constructor arguments are same as rgnKSelectRegionStep
    rgnKBasicSelectRgnStep(
        modCProcedure* proc,
        int seqNum,
        rgnCRegionTypeEnum en,
        bool stop_flip = false,
        bool commit_on_flip = false,
        bool askGeomMeshType = true,
        bool allowed_on_linked_part = false);

    // Normally the pick step will be executed before the basic step, thereby
    // putting all basic step buttons, etc. on the right.  Use this to force
    // the pick step to execute _after_ the basic step.
    void ExecutePickstepLast(bool tf = true) { psLast = tf; }

    //
    // Duplication of interface to modCBasicStep.
    // See that class for more info.
    //

    // Interface for toggle method
    void AddToggleMethod(const QString& stepName, int n, bool defState = false)
    {
        _basicStep.AddToggleMethod(stepName, n, defState);
    }
    void SetDefToggleState(int i, bool b)
    {
        _basicStep.SetDefToggleState(i, b);
    }

    bool GetToggleState(int i) const
    {
        return _basicStep.GetToggleState(i);
    }
    bool HasToggle() const
    {
        return _basicStep.HasToggle();
    }
    void setToggleLabel(int i, const QString& s, const QString& a)
    {
        _basicStep.setToggleLabel(i, s, a);
    }

    // Interface for combo method
    void AddComboMethod(const char* stepName, int nEntries, const QString& widgetAlias, int defChoice = 0) {
        _basicStep.AddComboMethod(stepName, nEntries, widgetAlias, defChoice);
    }

    void SetComboString(int i, const QString& promptString, int comboIndex = 0)
    {
        _basicStep.SetComboString(i, promptString, comboIndex);
    }

    int GetComboChoice(int comboIndex = 0) const
    {
        return _basicStep.GetComboChoice(comboIndex);
    }

    bool HasCombo() const { return _basicStep.HasCombo(); }

    // Interface for choice method
    void AddChoiceMethod(const char* s, int n, int def = 1, bool ovc = false)
    {
        _basicStep.AddChoiceMethod(s, n, def, ovc);
    }

    int GetActiveButton(int choiceIndex = 0) const
    {
        return _basicStep.GetActiveButton(choiceIndex);
    }

    bool HasChoiceButtons() const { return _basicStep.HasChoiceButtons(); }

    void SetChoiceLabel(int i, const QString& label, const QString& widgetAlias, int choiceIndex = 0)
    {
        _basicStep.setChoiceLabel(i, label, widgetAlias, choiceIndex);
    }


    // Interface for prompt method
    void AddPromptMethod(const char* stepName, const QString& widgetAlias)
    {
        _basicStep.AddPromptMethod(stepName, widgetAlias);
    }

    void SetPromptString(const QString& promptString, int num = 0)
    {
        _basicStep.SetPromptString(promptString, num);
    }

    // Returns the last changed method type
    modCBasicStep::methodTypeEnm LastMethodType() const
    {
        return _basicStep.LastMethodType();
    }

    const QString& LastMethodName() const
    {
        return _basicStep.LastMethodName();
    }

    virtual void ClearAll();
    //
    // Standard step interface methods
    //

    virtual void Execute(const modCMethodFactory*, modCStepReceiver*);
    virtual void Cancel();
    virtual void Suspend();
    virtual void Resume();

    virtual void Done(modCMethod* method);
    virtual void ValueChanged(modCMethod* method);

    // Inherited StepReceiver methods

    void StepTerminated(const  modCStep&);
    void StepAbort(const  modCStep&);
    virtual void StepValueChanged(const  modCStep&);
    virtual void SuspendOption();
    virtual void ResumeOption();
    virtual void EndMode();
    virtual bool FirstStep(const modCStep&);

private:
    modCStepReceiver* _myStepReceiver; // 248, 31
    modCBasicStep _basicStep; // 256

    bool _lastChangedStepIsBasic; // 1008

    bool psLast; // 1009
};

#endif