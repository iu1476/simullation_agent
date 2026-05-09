/* -*- mode: c++ -*- */
#ifndef modCTreeMethod_h
#define modCTreeMethod_h

//
// Begin Local Includes
//
#include <modCMethod.h>
#include <modCListPath.h> 


//
// Forward declarations
//
class modCTreeMethodImpl;

//
// Class definition
//
class modCTreeMethod : public modCMethod
{
public:
    modCTreeMethod(
        modCMethodReceiver* receiver,
        modCTreeMethodImpl* methodImpl
    );
    ~modCTreeMethod();

    //
    // Standard methods 
    //
    virtual void Execute();
    virtual void Cancel();
    virtual void Suspend();
    virtual void Resume();

    //
    // Method Receiver interface
    //
    virtual void ValueChanged(modCMethod*);
    virtual void Done(modCMethod*);

    //
    // Get the value. Each element of the returned list is a path
    // to a selected object.
    //
    modCListPath GetValue() const;

private:
    modCListPath choice;   // 16, a list of lists of strings
    modCTreeMethodImpl* methodImpl; // 48, 6
};

#endif  // #ifdef modCTreeMethod_h