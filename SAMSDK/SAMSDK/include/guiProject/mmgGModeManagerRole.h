/* -*- mode: c++ -*- */
#ifndef mmgGModeManagerRole_h
#define mmgGModeManagerRole_h

//
// Includes
//
// Begin local includes
#include <mmgGKerClntBase.h>
#include <mmgGGuiSrvrBase.h>
#include <QString>

//
// Forward declarations
//
class modGMode;
class mmgGModeInstaller;
class SAMPromptArea;
class modCToolsetMethodImpl;
class mmgGStepProxy;
class mmgGStrategy;
class omuPrimitive;
class omuPrimTuple;
class modCModeStateInfo;
class modCStepStateInfo;
class mdmCMouseInfo;
class omuPrimNumber;
class sesCPickGC;
//
// Class definition
//

class mmgGModeManagerRole : public mmgGGuiSrvrBase
{
private:
    // class mmgGJobClient;
    // Nested mmgGJobClient class.
    class mmgGJobClient : public mmgGKerClntBase
    {
    public:

        // constructor/destructor
        mmgGJobClient();
        ~mmgGJobClient();

    private:

        //  Mode related reply methods inherited from ReturnMethods
        virtual int BailoutReply(const void*);
        virtual int ModeStateChangeReply(const void*);
        virtual int CancelModeReply(const void*);

        // copy and assignment not provided
        // explicitly not provided
        mmgGJobClient(const mmgGJobClient&);

        // explicitly not provided
        mmgGJobClient& operator=(const mmgGJobClient&);                              

    };
public:
    friend class mmgGModeInstaller;
    friend class mmgGJobClient;

    // Public Interface to find the singleton instance of this Role
    static mmgGModeManagerRole* Instance();

    // Constructors, Destructor

    ~mmgGModeManagerRole();

    void Initialize();

    //
    // Incoming messages
    //
    virtual int SetPromptEvent(const void*);
    virtual int EnableBackupEvent(const void*);
    virtual int EnableCancelEvent(const void*);
    virtual int MethodInstalledEvent(const void*);
    virtual int SetOptionBtnEvent(const void*);
    virtual int MethodCanceledEvent(const void*);
    virtual int ModeStateChangeEvent(const void*);
    virtual int MethodSuspendEvent(const void*);
    virtual int MethodResumeEvent(const void*);
    virtual int ExceptionDetectedEvent(const void*);
    virtual int SetButtonStateEvent(const void*);
    virtual int LockGuiEvent(const void*);
    virtual int UnlockGuiEvent(const void*);
    virtual int CommitDataEvent(const void*);
    virtual int MethodResetEvent(const void*);
    virtual int PickValuesEvent(const void*);
    virtual int SetMB3InstallerEvent(const void*);
    virtual int SuspendMB3InstallerEvent(const void*);
    virtual int ResumeMB3InstallerEvent(const void*);
    virtual int SetMB3ContextEvent(const void*);
    virtual int CustomStepExceptionEvent(const void*);


    //
    // Outgoing messages
    //
    void InstallMode(const QString& name, const omuPrimitive*);
    void CancelMode();
    void ModeStateChange(const modCModeStateInfo*);
    void StepStateChange(const modCStepStateInfo*);
    void DirectManipulation(const mdmCMouseInfo*);
    void OptionCB(const omuPrimNumber*);

    // Pass val = 0 for bailout check, val = 1 for backup check
    int CheckBailout(int unsavedData, QString& confirmMsg, int val = 0);

    void ExecutePickStep(const sesCPickGC* pickArgs);
    void ExecuteLoopPickStep(const sesCPickGC* pickArgs);
    void ExecuteOrderedPickStep(const sesCPickGC* pickArgs);
    void ReexecutePickStep();
    void ClearPickStack();
    void EndPicking();
    void SuspendPickStep();
    void ResumePickStep();
    void CancelPickStep();
    void ExecuteSketchStep(const omuPrimTuple* sketchArgs);
    void SuspendSketchStep();
    void ResumeSketchStep();
    void CancelSketchStep();
    void ClearSketchStack();
    void EndSketching();
    void DeactivateSketching();
    //
    // Interaface to mode role private state.
    //
    void setCurrentMode(modGMode*);

    // Note: the following methods MUST inline to avoid uphill calls
    // Was made public to install forms for dialogs
    static mmgGModeManagerRole* ModeRole() { return TheModeManager; }

    //  Note: the method MUST be virtual to avoid an uphill call
    virtual void ModeInstaller(modGMode*); // install the mode.

    mmgGStepProxy* getStepProxy() const { return stepProxy; }

    static void Finalize();


private:

    static mmgGModeManagerRole* theInstance;  // singleton
    mmgGModeManagerRole();


    static void OptionDataCB(void*, void*);
    static mmgGModeManagerRole* TheModeManager;  //stand-in for the mode mgr.

    modGMode* mode;	// 48, 6 this is the current mode.

    SAMPromptArea* promptAreaAFX; // 56, 7


    mmgGStepProxy* stepProxy; // 64, 8
    mmgGStrategy* strategy; // 72, 9

    QString bailoutConfirmMsg; // 80, 10; 88, 11
    int bailoutValue; // 96, 24

    mmgGJobClient* proxy; // 102, 13
};

#endif  // #ifdef mmgGModeManagerRole_h