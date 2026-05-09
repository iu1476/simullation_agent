/* -*- mode: c++ -*- */
#ifndef mmgGToggleMethodImpl_h
#define mmgGToggleMethodImpl_h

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
class QObject;
class SAMPromptArea;
class modCStepStateInfo;
class mdmCMouseInfo;

//
// Class definition
//

class mmgGToggleMethodImpl : public modCToggleMethodImpl
{
public:
    // Constructors, Destructor
    mmgGToggleMethodImpl(
        const cowListString& list,
        const cowListInt& _toggleState,
        const cowListString& aliases
    );

    ~mmgGToggleMethodImpl();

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


    static void onCmdToggleActivated(QObject* w);

private:
    SAMPromptArea* promptArea; // 120, 15
    bool isSuspended;  // 128 guard repeating suspend logic in  cancel
    bool resentMB2; // 129
    int myNum; // 132, 33

    //  Static callback functions


    static void DoneProc(void*, void*);
};

#endif  // #ifdef mmgGToggleMethodImpl_h