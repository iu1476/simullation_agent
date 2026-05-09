/* -*- mode: c++ -*- */
#ifndef mmgGDisambiguateMethodImpl_h
#define mmgGDisambiguateMethodImpl_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//
#include <mmgGButtonMethodImpl.h>

//
// Forward Declarations
//
class modCStepStateInfo;
class mdmCMouseInfo;


//
// Class definition
//

class mmgGDisambiguateMethodImpl : public modCMethodImpl
{
public:
    // Constructors, Destructor

    mmgGDisambiguateMethodImpl(mmgGButtonMethodImpl*);

    ~mmgGDisambiguateMethodImpl();

    //
    // Standard methods
    //
    virtual void Execute();
    virtual void Cancel();
    virtual void Suspend();
    virtual void Resume();

    //  called by mmgGfinalize to delete static data
    static void Finalize();

    static void onCmdBtnActivate(QObject* w);

private:

    //  virtuals from base class
    virtual void ExternalDone(const modCStepStateInfo*);
    virtual void ExternalValueChanged(const modCStepStateInfo*);
    virtual void ExternalDirectManipulation(const mdmCMouseInfo*);

    static mmgGButtonMethodImpl* myButton;
    //  Static callback functions
};

#endif  // #ifdef mmgGDisambiguateMethodImpl_h