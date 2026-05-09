/* -*- mode: c++ -*- */
#ifndef modCButtonMethod_h
#define modCButtonMethod_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//
#include <modCMethod.h>

//
// Forward declarations
//
class modCButtonMethodImpl;
//
// Class definition
//

class modCButtonMethod : public modCMethod
{
public:
    modCButtonMethod(
        modCMethodReceiver*,     // the recipient of the data collected 
        modCButtonMethodImpl*    // ChoiceMethod will delete this memory. 
    );
    ~modCButtonMethod();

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
    int GetIndex() { return selectedIndex; };

protected:
    int selectedIndex; // 16, 4
    modCButtonMethodImpl* methodImpl; // 24, 3
};


#endif  // #ifdef modCButtonMethod_h