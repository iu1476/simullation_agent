/* -*- mode: c++ -*- */
#ifndef mmgKToolsetMethodImpl_h
#define mmgKToolsetMethodImpl_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//
#include <QString>
#include <modCToolsetMethodImpl.h>

//
// Forward Declarations
//
class modCStrategy;
//
// Class definition
//

class mmgKToolsetMethodImpl : public modCToolsetMethodImpl
{
public:
    // Constructors, Destructor

    mmgKToolsetMethodImpl(
        modCStrategy* strategy,
        const QString& methodName,
        const QString&
    );

    virtual void Execute();
    virtual void Cancel();
    virtual void Suspend();
    virtual void Resume();

    //
    // External interface to the method implementation.
    //
    virtual void ExternalDone(const  modCStepStateInfo*);
    virtual void ExternalValueChanged(const  modCStepStateInfo*);
    virtual void ExternalDirectManipulation(
        const  mdmCMouseInfo*
    );

    virtual modCToolsetMethodImpl* Copy() const;

protected:
    modCStrategy* strategy; // 40, 5
    QString methodName; // 48, 6

};


#endif  // #ifdef mmgKToolsetMethodImpl_h