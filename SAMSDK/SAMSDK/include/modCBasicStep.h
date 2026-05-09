#ifndef modCBasicStep_h
#define modCBasicStep_h

//
// Begin Local Includes
#include <modCStep.h>

#include <cowListString.h>
#include <cowListInt.h>
#include <omuVarrayPtr.h>
#include <omuVarrayInt.h>

#include <BasicConstants.h>
// End local includes

//
// Forward declarations
class modCMethod;
class modCStepReceiver;
class modCMethodFactory;
class modCProcedure;


///////////////////////////////////////////////////////////////////////////////
// Class declaration

class modCBasicStep : public modCStep
{
public:
    modCBasicStep(const modCProcedure* proc, int seqNum);

    virtual ~modCBasicStep();

    //******************  TOGGLE METHOD  *********************************

    // All toggle buttons will initially be given defState
    void AddToggleMethod(const QString& stepName, int nToggles, bool defState = false);
    // Individually set state of toggles (before execution)
    // (toggle button indices are 0, 1, ...)
    void SetDefToggleState(int i, bool b);
    bool GetToggleState(int i) const;
    bool HasToggle() const { return (_toggleState.Length() > 0); }
    void setToggleLabel(int i, const QString& label, const QString& alias);
	void ToggleSuspend();
	void ToggleResume();

    //******************* COMBO METHOD ***********************************

    void AddComboMethod(const QString& stepName, int nEntries, const QString& widgetAlias, int defChoice = 0);
    void SetComboString(int i, const QString& comboString, int comboIndex = 0);
    int GetComboChoice(int comboIndex = 0) const;
    bool HasCombo() const { return _comboChoice.Length() > 0 ? true : false; }

    //****************** CHOICE METHOD (BUTTONS) ************************

    // Button choice == 0 means nothing selected.  Buttons are 1, 2, ...
    void AddChoiceMethod(const QString& stepName, int nButtons, int defChoice = 1, bool onlyValueChanged = false);
	void ButtonSuspend();
	void ButtonResume();
    int GetActiveButton(int choiceIndex = 0) const;
    bool HasChoiceButtons() const;
    void setChoiceLabel(int i, const QString& label, const QString& widgetAlias, int choiceIndex = 0);

    //*******************  PROMPT METHOD ********************************

    // Prompt method may consist of a number of strings.  This allows prompts
    // to be dynamically constructed from multiple resources.
    void AddPromptMethod(const QString& stepName, const QString& widgetAlias);
    void SetPromptString(const QString& promptString, int num = 0);

    //*******************  FLOAT METHOD ********************************
    // (Only one of these may be added to the step)
    void AddFloatMethod(
        double defaultValue,
        const QString& widgetAlias,
        double low = -DBL_MAX,
        double high = DBL_MAX,
        bool lowInclusive = true,
        bool highInclusive = true,
        bool blank = false
    );
    double GetFloatValue() { return _floatDefaultValue; };
	void SetFloatValue(double value) { _floatDefaultValue = value; }

	//*******************  STRING METHOD ********************************
	void AddStringMethod(const QString& stepName, const QString& defaultValue, const QString& widgetAlias, int &col);
	QString GetStringValue() const   { return _strValue; }
	void StringSuspend();
	void StringResume();
	//*******************  INTEGER METHOD ********************************
	// (Only one of these may be added to the step)
	void AddIntegerMethod(
		double defaultValue,
		const QString& widgetAlias,
		double low = -DBL_MAX,
		double high = DBL_MAX,
		bool lowInclusive = true,
		bool highInclusive = true,
		bool blank = false
	);
	int GetIntegerValue() { return _integerDefaultValue; };
	void SetIntegerValue(int value) { _integerDefaultValue = value; }
    //********************************************************************

    enum methodTypeEnm 
    {
        ToggleEnm = 1,
        ComboEnm,
        ChoiceEnm,
        PromptEnm,
        FloatEnm,
        StringEnm,
		IntEnm,
        UnknownTypeEnm
    };

    /// Returms type of last method invoked..
    methodTypeEnm LastMethodType() const;

    methodTypeEnm ValueChangedMethodType() const;
    void SetValueChangedMethodType(methodTypeEnm mte) { valueChangedMethodType = mte; }
    // Returns the step name associated with the last method invoked..
    const QString& LastMethodName() const;
    void ClearLastMethod() { _lastMethodIndex = -1; }

    // Ordinarily the method receiver should be THIS.  Use the following if
    // this step is being used within another step (not derived from this class).
    void SetMethodReceiver(modCStep* rcvr) { _thisStep = rcvr; }

    // This may be used by derived/owner steps within ValueChanged, etc.
    bool OwnsMethod(modCMethod* method) const;

    //
    // Standard interface
    //
    virtual void Execute(const modCMethodFactory* factory, modCStepReceiver* receiver);
    virtual void Cancel();
    virtual void Suspend();
    virtual void Resume();
    virtual void Done(modCMethod* method);
    virtual void ValueChanged(modCMethod* method);

protected:

    const modCProcedure* _proc; // 40, 5
    modCStepReceiver* _stepReceiver; // 48, 6
    modCStep* _thisStep; // 56, 7
    const modCMethodFactory* _factory; // 64, 8
    omuVarrayPtr _methods; // 72
    omuVarrayInt _types; // 104

    methodTypeEnm valueChangedMethodType; // 136, 34

    void DeleteMethods();
    void GetValues(modCMethod*, bool value_changed);

private:

    // Execute the methods
    modCMethod* ExecuteToggleMethod(int);
    modCMethod* ExecuteComboMethod(int);
    modCMethod* ExecuteChoiceMethod(int);
    modCMethod* ExecuteOptionMenuMethod(int);
    modCMethod* ExecutePromptMethod(int);
    modCMethod* ExecuteFloatMethod(int);
    modCMethod* ExecuteStringMethod(int);
	modCMethod* ExecuteIntegerMethod(int);

    int GetGlobalIndex(methodTypeEnm typeEnm, int typeIndex) const;

    cowListString _names; // 144
    const QString _blankString; // 176, 22; 184, 23

    cowListString _toggleStrings; // 192
    cowListString _toggleAliases; // 224
    cowListInt _toggleState; // 256
    cowListInt _nToggleButtons; // 288

    cowListString _comboStringList; // 320
    cowListInt _comboNumEntries; // 352
    cowListInt _comboChoice; // 384
    QString  _comboAlias; // 416, 52; 424, 53

    cowListString _choiceStrings;// 432
    cowListString _choiceAliases; // 464
    cowListInt _activeChoiceButton; // 496
    cowListInt _nChoiceButtons; // 528
    cowListInt _choiceOnlyValueChanged; // 560

    cowListString _promptStrings; // 592
    // todo, cowListInt _activeMenuItem; // 624
    // todo, cowListInt _nMenuItems; // 656

    // todo, cowListString _promptStringList; // 688
    QString _promptAlias; // 624, 78; 632, 79

    double _floatDefaultValue; // 640, 80
    double _floatValue; // 648, 81
    double _floatLow; // 656, 82
    double _floatHigh; // 664, 83
    QString _floatAlias; // 672, 84; 680, 85

    bool _floatLowInclusive; // 688
    bool _floatHighInclusive; // 689
    bool _floatBlank; // 690

    QString _strDefaultValue; //  696, 87; 704, 88
    QString _strValue; //  696, 87; 704, 88
	QString _strAlias;
	int _numCol;
    // todo, QString 712, 89; 720, 90
    // todo, QString 728, 91; 736, 92

    int _lastMethodIndex;  // 744, 186 Index of last method changed/done

	int _integerDefaultValue; 
	int _integerValue; 
	int _integerLow; 
	int _integerHigh; 
	QString _integerAlias; 

	bool _integerLowInclusive; 
	bool _integerHighInclusive; 
	bool _integerBlank; 

};

#endif