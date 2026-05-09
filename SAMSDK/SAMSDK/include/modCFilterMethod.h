/* -*- mode: c++ -*- */
#ifndef modCFilterMethod_h
#define modCFilterMethod_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//
#include <modCMethod.h>
#include <cowListInt.h> 
#include <omuPrimStrDictionary.h> 

//
// Forward declarations
//
class modCFilterMethodImpl;
//
// Class definition
//

class modCFilterMethod : public modCMethod
{
public:
    modCFilterMethod(
        modCMethodReceiver*,     // the recipient of the data collected 
        modCFilterMethodImpl*    // FilterMethod will delete this memory. 
    );
    ~modCFilterMethod();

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
    void Reset(const omuPrimStrDictionary&);

    //
    // Get the value of the various filter buttons
    //
    cowListInt GetFilterState() { return filterState; }

private:
    modCFilterMethodImpl* methodImpl;
    cowListInt filterState;


};

#endif  // #ifdef modCFilterMethod_h