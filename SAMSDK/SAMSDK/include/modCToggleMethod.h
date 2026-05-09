/* -*- mode: c++ -*- */
#ifndef modCToggleMethod_h
#define modCToggleMethod_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//
#include <modCMethod.h>
#include <cowListInt.h> 

//
// Forward declarations
//
class modCToggleMethodImpl;
//
// Class definition
//

class modCToggleMethod : public modCMethod
{
public:
    modCToggleMethod(
        modCMethodReceiver*,     // the recipient of the data collected 
        modCToggleMethodImpl*    // ToggleMethod will delete this memory. 
    );
    ~modCToggleMethod();

    //
    // Standard methods 
    //
    virtual void Execute();
    virtual void Cancel();
    virtual void Suspend();
    virtual void Resume();

    //
    // Method Reciever interface
    //
    virtual void ValueChanged(modCMethod*);
    virtual void Done(modCMethod*);

    //
    // Get the value as a string, int, or float.
    //
    cowListInt GetToggleState() { return toggleState; };

protected:
    cowListInt toggleState; // 16
    modCToggleMethodImpl* methodImpl; // 48, 6
};


#endif  // #ifdef modCToggleMethod_h