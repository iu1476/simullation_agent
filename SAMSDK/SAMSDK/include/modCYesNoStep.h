/* -*- mode: c++ -*- */
#ifndef modCYesNoStep_h
#define modCYesNoStep_h

//
// Begin Local Includes
//
#include <cowListString.h>
#include <cowListString.h>
#include <modCStep.h>

//
// Forward Declarations.
//
class modCProcedure;
class modCMethodFactory;
class modCButtonMethod;
class modCIconBtnMethod;

//
// Class definition
//

enum modCDefaultButton
{
    modC_BUTTON_1 = 1,
    modC_BUTTON_2 = 2,
    modC_BUTTON_3 = 3,
    modC_BUTTON_4 = 4,
    modC_NO_DEFAULT = -1
};

class modCYesNoStep : public modCStep
{
public:
    // Constructors, Destructor

    // new constructor will build resource string for button labels
    // needs to know number of buttons and step name to build resource string
    modCYesNoStep(
        modCProcedure* _procedure,
        const QString&  _sname,                // step name
        int _sequence = 0,
        modCDefaultButton _defChoice = modC_BUTTON_1,
        bool _onlyValueChanged = false     // only call value changed not done
    );

    // constructor taking pixmap data.  Icons can no longer be constructed in the kernel
    // and the only tow procedures using icon buttons and the vis plot options and animation.
    // Therefore the pixdata is just a pointer to a uint long and two different values are used to 
    // to indicate if the icons are for plot options or animation.  If the value is 0xfade1c0d then
    // the plot options icons will be used.  If the valuue is 0xface1b0d then animation icons will be used.
    modCYesNoStep(
        modCProcedure* _procedure,
        int _num,                          // number of choices
        uint* pixData,
        int _sequence = 0,
        modCDefaultButton _defChoice = modC_BUTTON_1,
        bool _onlyValueChanged = false    // only call value changed not done
    );

    ~modCYesNoStep();

    // Member functions

    void SetDefaultButton(modCDefaultButton);

    //
    // Required interface steps must support.
    //
    virtual void Execute(const modCMethodFactory*, modCStepReceiver*);
    virtual void Cancel();
    virtual void Suspend();
    virtual void Resume();

    //
    // Method Receiver interface
    //
    // Done is a required interface. must be implemented
    virtual void Done(modCMethod*);
    virtual void ValueChanged(modCMethod*);


    int GetChoice() { return selection; };
    void appendButtonLabel(const QString& label, const QString& alias);
    void setAlias(int icnBtnNum, const QString& alias);

private:
    cowListString buttons; // 40
    uint* pixArr; // 72, 9
    int numPixButtons; // 80, 20
    bool onlyValueChanged; // 84
    cowListString aliasList; // 88

    int selection; // 120, 30
    int defChoice; // 124, 31
    modCButtonMethod* method; // 128, 16
    modCIconBtnMethod* icon_method; // 136, 17
};

#endif  // #ifdef modCYesNoStep_h