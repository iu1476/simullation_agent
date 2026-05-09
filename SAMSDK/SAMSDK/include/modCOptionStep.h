/* -*- mode: c++ -*- */
#ifndef modCOptionStep_h
#define modCOptionStep_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//
#include <modCStep.h>
#include <cowListInt.h> 
#include <cowListString.h> 

//
// Forward Declarations.
//
class modCMethodFactory;
class modCProcedure;
class modCComboMethod;

//
// Class definition
//

class modCOptionStep : public modCStep
{
public:
    // Constructors, Destructor

    modCOptionStep(
        modCProcedure* _procedure,
        const QString& _sname,                // step name
        int _sequence = 0,
        int _defChoice = 1,
        const QString& alias = QString()
    );
    ~modCOptionStep();

    // Member functions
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

    //
    // GetValue interface. This is how procedures retrieve the value
    //
    int GetChoice() { return selection; };
    void appendOptionLabel(const QString& label);

private:
    modCComboMethod* method; // 40, 5
    cowListString options; // 48
    int selection;            // 80, 20, save choice entered returned through GetChoice
    int defChoice;            // 84, 21, save choice entered returned through GetChoice
    QString optionAlias; // 88, 11; 96, 12
};

#endif  // #ifdef modCOptionStep_h