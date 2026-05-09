/* -*- mode: c++ -*- */
#ifndef mmgGPromptMethodImpl_h
#define mmgGPromptMethodImpl_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//
#include <modCPromptMethodImpl.h>
//
// Forward Declarations
//
class modCStepStateInfo;
class mdmCMouseInfo;


//
// Class definition
//

class mmgGPromptMethodImpl : public modCPromptMethodImpl
{
public:
    // Constructors, Destructor
    mmgGPromptMethodImpl(const QString& _prompt, const QString & widgetAlias);
    ~mmgGPromptMethodImpl();

    //
    // Standard methods
    //
    virtual void Execute();
    virtual void Cancel();
    virtual void Suspend();
    virtual void Resume();

    //
    // External interface to the method implementation.
    //
    virtual void ExternalDone(const modCStepStateInfo*);
    virtual void ExternalValueChanged(const modCStepStateInfo*);
    virtual void ExternalDirectManipulation(const mdmCMouseInfo*);

    virtual void ResetData(const QString&);

private:
    bool isSuspended;  // 56 guard repeating suspend logic in cancel
    int myNum; // 60, 15
};


#endif  // #ifdef mmgGPromptMethodImpl_h
