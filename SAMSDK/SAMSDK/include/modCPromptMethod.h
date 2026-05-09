/* -*- mode: c++ -*- */
#ifndef modCPromptMethod_h
#define modCPromptMethod_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//
#include <modCMethod.h>
#include <QString>
//
// Forward declarations
//
class modCPromptMethodImpl;
//
// Class definition
//

class modCPromptMethod : public modCMethod
{
public:
    modCPromptMethod(
        modCMethodReceiver*,     // the recipient of the data collected 
        modCPromptMethodImpl*    // PromptMethod will delete this memory. 
    );
    ~modCPromptMethod();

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

    void ResetData(const QString& data);

protected:
    modCPromptMethodImpl* methodImpl; // 16, 2
};


#endif  // #ifdef modCPromptMethod_h