/* -*- mode: c++ -*- */
#ifndef mmgKToggleMethodImpl_h
#define mmgKToggleMethodImpl_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//
#include <modCToggleMethodImpl.h>

//
// Forward Declarations
//
class modCStrategy;
//
// Class definition
//

class mmgKToggleMethodImpl : public modCToggleMethodImpl
{
public:
    // Constructors, Destructor
    mmgKToggleMethodImpl(
        const cowListString& toggles,
        modCStrategy* strategy,
        const QString& methodName,
        const cowListInt&,
        const cowListString& aliases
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

protected:
    modCStrategy* strategy; // 120, 15
    QString methodName; // 128, 16; 136, 17

};

#endif  // #ifdef mmgKToggleMethodImpl_h