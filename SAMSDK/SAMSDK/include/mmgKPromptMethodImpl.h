/* -*- mode: c++ -*- */
#ifndef mmgKPromptMethodImpl_h
#define mmgKPromptMethodImpl_h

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
class modCStrategy;
//
// Class definition
//

class mmgKPromptMethodImpl : public modCPromptMethodImpl
{
public:
    // Constructors, Destructor
    mmgKPromptMethodImpl(
        modCStrategy* strategy,
        const QString& methodName,
        const QString&,
        const QString&
    );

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

protected:
    modCStrategy* strategy; // 56, 7
    QString methodName; // 64, 8; 72, 9

};

#endif  // #ifdef mmgKPromptMethodImpl_h