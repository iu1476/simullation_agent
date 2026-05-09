/* -*- mode: c++ -*- */
#ifndef mmgKFilterMethodImpl_h
#define mmgKFilterMethodImpl_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//
#include <modCFilterMethodImpl.h>
#include <QString>

//
// Forward Declarations
//
class modCStrategy;
//
// Class definition
//

class mmgKFilterMethodImpl : public modCFilterMethodImpl
{
public:
    // Constructors, Destructor
    mmgKFilterMethodImpl(
        const omuPrimStrDictionary&,
        modCStrategy* strategy,
        const QString& methodName
    );

    virtual void Execute();
    virtual void Cancel();
    virtual void Suspend();
    virtual void Resume();

    virtual void Reset(const omuPrimStrDictionary&);
    //
    // External interface to the method implementation.
    //
    virtual void ExternalDone(const modCStepStateInfo*);
    virtual void ExternalValueChanged(const modCStepStateInfo*);
    virtual void ExternalDirectManipulation(const mdmCMouseInfo*);

protected:
    modCStrategy* strategy; // 144, 18
    QString methodName;

};

#endif  // #ifdef mmgKFilterMethodImpl_h