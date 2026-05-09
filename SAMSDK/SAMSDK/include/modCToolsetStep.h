/* -*- mode: c++ -*- */
#ifndef modCToolsetStep_h
#define modCToolsetStep_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//
#include <modCStep.h>
#include <cowListString.h> 

//
// Forward Declarations.
//
class modCMethodFactory;
class modCProcedure;
class modCToolsetMethod;
class modCButtonMethod;

//
// Class definition
//

class modCToolsetStep : public modCStep
{
public:
    // Constructors, Destructor

    modCToolsetStep(
        QString _tsName,
        int _sequence = 0
    );
    ~modCToolsetStep();

    // Member functions
    //
    // Required interface Steps must support.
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

private:
    modCToolsetMethod* toolMethod; // 40, 5
    // create a done button - choice method of 1 - 
    // user can then terminate toolset either by pressing mb2 
    // or pressing done btn
    modCButtonMethod* doneMethod; // 48, 6
    QString toolsetName; // 56, 7; 64, 8
    cowListString buttons; // 72, 18 define resource string for done button
    QString buttonAlias; // 104, 13; 112, 14
};


#endif  // #ifdef modCToolsetStep_h