/* -*- mode: c++ -*- */
#ifndef modCDialogMethod_h
#define modCDialogMethod_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//
#include <modCMethod.h>
#include <omuPrimTuple.h>

//
// Forward declarations
//
class modCDialogMethodImpl;

//
// Class definition
//

class modCDialogMethod : public modCMethod
{
public:
    modCDialogMethod(
        modCMethodReceiver*,     // the recipient of the data collected 
        modCDialogMethodImpl*    // DialogMethod will delete this memory. 
    );
    ~modCDialogMethod();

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

    // reset the user data of an executing dialog step
    void ResetData(const omuPrimTuple& resetVal);
    //
    // Get the value as a array of object pointers
    //
    const omuPrimTuple& GetValues() { return values; }

protected:
    modCDialogMethodImpl* methodImpl; // 16, 2
    omuPrimTuple    values;     // 24 dialog data passed as object array
};

#endif  // #ifdef modCDialogMethod_h