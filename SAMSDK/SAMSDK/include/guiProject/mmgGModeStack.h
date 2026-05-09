/* -*- mode: c++ -*- */
#ifndef mmgGModeStack_h
#define mmgGModeStack_h


//
// Begin Local Includes
//

#include <QString>

#include <omnSimpleCallback.h>
//
// Forward Declarations
//
class modCMode;

//
// Class definition
//

class mmgGModeInstaller;
class mmgGModeStack
{
public:
    friend class mmgGModeInstaller;
    // Constructors, Destructor
    ~mmgGModeStack();
    static mmgGModeStack* Instance();

    static void Finalize();

    //
    // General client interface
    //
    void CancelTopMode(	          // cancel the mode on top of the stack
        omnCallback<bool>*);	  // call this callback when cancel completes
    void CancelAllProcs(	  // cancel all the procedures in the stack
        omnCallback<bool>*,	  // call this callback when cancel completes
        bool forCurrency = false);
    void CancelAllFormsAndProcs(  // cancel all the modes in the stack
        omnCallback<bool>*,	  // call this callback when cancel completes
        bool forCurrency = false);

    void CancelRequest(
        mmgGModeInstaller* installer,
        omnCallback<bool>* cb = NULL
    );
    //  Resume the mode on top of the stack resetting the suspend flag.
    bool ResumeTopMode();          // Resume the mode on top of the stack

    // Synchronous mode canceling -  FOX and mfx only !
    bool CancelTopMode();
    bool CancelAllProcs();

    //
    // mmgGStrategy interface
    //
    void CancelComplete(bool canceled);

    void ModeComplete();

    // methods called by canvas to let modes know of vp changes
    void setCurrentView(int vid);
    void deleteView(int vid);


    mmgGModeInstaller* Top();
    QString TopModeName();
    modCMode* TopMmode();
    bool cancelForCurrencyChange; // 0, 0
    int currentView; // 4, 1
    int suspendedView; // 8, 2

private:
    //
    // Mode Installer interface.
    //

    void InstallRequest(mmgGModeInstaller* installer);

    mmgGModeStack();


    // Support for synchronous mode cancelling.

    enum 
    {
        // These enums must not be 0.
        MODES_CANCELLED = 1,
        MODES_NOT_CANCELLED
    };

    void* condition; // 16, 2
    void onModesCancelled(bool succ);

    static void FormCancelCB(
        void* clientData,
        bool
    );
    omnCallback<bool>* formAndModeCB; // 24, 3
};

typedef omnSimpleCallback<mmgGModeStack> mmgGModeStackCancelModeCB;

#endif  // #ifdef mmgGModeStack_h