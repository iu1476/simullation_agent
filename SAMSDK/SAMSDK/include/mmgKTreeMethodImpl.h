/* -*- mode: c++ -*- */
#ifndef mmgKTreeMethodImpl_h
#define mmgKTreeMethodImpl_h

//
// Begin Local Includes
//
#include <modCTreeMethodImpl.h>

//
// Forward Declarations
//
class modCStrategy;

//
// Class definition
//
class mmgKTreeMethodImpl : public modCTreeMethodImpl
{
public:
    // Constructors, Destructor
    mmgKTreeMethodImpl(
        modCStrategy* strategy,
        const QString& methodName,
        const QString& treeAlias,
        const cowListString& patterns
    );
    virtual ~mmgKTreeMethodImpl();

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
    modCStrategy* strategy; // 104, 13
    QString methodName; // 112, 14; 120, 15
};

#endif  // #ifdef mmgKTreeMethodImpl_h