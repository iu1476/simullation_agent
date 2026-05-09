/* -*- mode: c++ -*- */
#ifndef modCComboMethod_h
#define modCComboMethod_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//
#include <modCMethod.h>
#include <cowListString.h> 

//
// Forward declarations
//
class modCComboMethodImpl;
//
// Class definition
//

class modCComboMethod : public modCMethod
{
public:
    modCComboMethod(
        modCMethodReceiver*,     // the recipient of the data collected 
        modCComboMethodImpl*    // ComboMethod will delete this memory. 
    );
    ~modCComboMethod();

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
    int  GetValue() const { return choice; }
    QString GetValueAsString() const { return choiceStr; }

    // reset the user data of an executing dialog step
    void ResetData(const cowListString& resetVal, int choice);

private:
    int choice;   // 16, 4 position of string selected 1 based
    QString choiceStr; // 24, 3; 32, 4
    modCComboMethodImpl* methodImpl; // 40, 5
};


#endif  // #ifdef modCComboMethod_h
