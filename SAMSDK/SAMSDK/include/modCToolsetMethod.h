/* -*- mode: c++ -*- */
#ifndef modCToolsetMethod_h
#define modCToolsetMethod_h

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
class modCToolsetMethodImpl;
//
// Class definition
//

class modCToolsetMethod : public modCMethod
{
public:
    modCToolsetMethod(
        modCMethodReceiver*,     // the recipient of the data collected 
        modCToolsetMethodImpl*    // ToolsetMethod will delete this memory. 
    );
    ~modCToolsetMethod();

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

protected:
    modCToolsetMethodImpl* methodImpl; // 16, 2
};


#endif  // #ifdef modCToolsetMethod_h