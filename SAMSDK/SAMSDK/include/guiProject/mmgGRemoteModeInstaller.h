/* -*- mode: c++ -*- */
#ifndef mmgGRemoteModeInstaller_h
#define mmgGRemoteModeInstaller_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//
#include <mmgGModeInstaller.h>
//
// Forward Declarations
//
class  mmgGModeManagerRole;

//
// Class definition
//

class mmgGRemoteModeInstaller : public mmgGModeInstaller
{
public:
    // Constructors, Destructor

    mmgGRemoteModeInstaller(
        const QString& nameOfMode,    // name of the mode to install.
        mmgGModeInstaller::ModeTypeEnm type,
        mmgGModeInstaller::installProcedureCBtype _cb = 0,//cb get install data
        void* _clientData = 0,         // this ptr passed to cb
        mmgGModeInstaller::termProcedureCBtype _cb2 = 0,//termination cb
        void* _clientData2 = 0,    // this ptr passed to termination cb
        managementEnm mng = NORMAL_HANDLING
    );

    ~mmgGRemoteModeInstaller();


    //
    // The Mode interface that we exposing to the Mode Stack
    //
    virtual void Suspend();	// Suspend the mode momentarily
                // to allow a mode of a different type to
                // be installed.
    virtual void Resume();	// Resume the mode.
    virtual void Cancel(mmgGModeStack*);	// cancel the mode Returns


protected:
    virtual void ConstructModeHook();
    virtual void DestroyModeHook();
    virtual void Backup();	// backup one step in the mode.

private:
    mmgGModeManagerRole* modeManager;  /// 192, 24 used to send messages to the JOB.

    int modeCreated;		// 200, 50 has the mode been created?
    int modeCanceled;		// 204, 51 has the mode been canceled?

    //
    // Copy constructor and assignment operator with no definitions.
    //
    mmgGRemoteModeInstaller(const mmgGRemoteModeInstaller&);
    mmgGRemoteModeInstaller& operator=(const mmgGRemoteModeInstaller&);

};

#endif  // #ifdef mmgGRemoteModeInstaller_h