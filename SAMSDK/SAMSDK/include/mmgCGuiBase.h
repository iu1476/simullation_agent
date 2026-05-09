/* -*- mode: c++ -*- */

#ifndef mmgCGuiBase_h
#define mmgCGuiBase_h

#include <ipcArchitecture.h>
//
// When a Method is installed in the Kernel the METHOD_INSTALLED_EVENT is sent
// When a Method in the KER is canceled the  METHOD_CANCEL_EVENT    is sent
// When a Method in the KER is modified the  METHOD_CHANGED_EVENT   is sent
// When a Prompt is set in the Kernel the  SET_PROMPT_EVENT       is sent
//
//#define MMGC_RENDERER_READY_EVENT	    ((TYP_FAC_Mot_mmg_srvr << 16) | 0x0001)
#define MMGC_METHOD_INSTALLED_EVENT	    ((TYP_FAC_Mot_mmg_srvr << 16) | 0x0002)
#define MMGC_METHOD_CANCELED_EVENT	    ((TYP_FAC_Mot_mmg_srvr << 16) | 0x0003)
#define MMGC_METHOD_CHANGED_EVENT	    ((TYP_FAC_Mot_mmg_srvr << 16) | 0x0004)
#define MMGC_MODE_STATE_EVENT		    ((TYP_FAC_Mot_mmg_srvr << 16) | 0x0005)
#define MMGC_SET_PROMPT_EVENT		    ((TYP_FAC_Mot_mmg_srvr << 16) | 0x0006)
#define MMGC_ENABLE_BACKUP_EVENT	    ((TYP_FAC_Mot_mmg_srvr << 16) | 0x0007)
#define MMGC_SET_OPTION_BTN_EVENT	    ((TYP_FAC_Mot_mmg_srvr << 16) | 0x0008)
#define MMGC_METHOD_SUSPEND_EVENT	    ((TYP_FAC_Mot_mmg_srvr << 16) | 0x0009)
#define MMGC_METHOD_RESUME_EVENT	    ((TYP_FAC_Mot_mmg_srvr << 16) | 0x0010)
#define MMGC_EXC_DETECTED_EVENT		    ((TYP_FAC_Mot_mmg_srvr << 16) | 0x0011)
#define MMGC_SET_BUTTON_STATE_EVENT	    ((TYP_FAC_Mot_mmg_srvr << 16) | 0x0012)
#define MMGC_LOCK_GUI_EVENT		    ((TYP_FAC_Mot_mmg_srvr << 16) | 0x0020)
#define MMGC_UNLOCK_GUI_EVENT		    ((TYP_FAC_Mot_mmg_srvr << 16) | 0x0021)
#define MMGC_COMMIT_DATA_EVENT		    ((TYP_FAC_Mot_mmg_srvr << 16) | 0x0022)
#define MMGC_METHOD_RESET_EVENT		    ((TYP_FAC_Mot_mmg_srvr << 16) | 0x0023)
#define MMGC_ENABLE_CANCEL_EVENT	    ((TYP_FAC_Mot_mmg_srvr << 16) | 0x0024)
#define MMGC_PICK_VALUES_EVENT		    ((TYP_FAC_Mot_mmg_srvr << 16) | 0x0025)
#define MMGC_SET_MB3_INSTALLER_EVENT	    ((TYP_FAC_Mot_mmg_srvr << 16) | 0x0026)
#define MMGC_SUSPEND_MB3_INSTALLERS_EVENT   ((TYP_FAC_Mot_mmg_srvr << 16) | 0x0027)
#define MMGC_RESUME_MB3_INSTALLERS_EVENT    ((TYP_FAC_Mot_mmg_srvr << 16) | 0x0028)
#define MMGC_SET_MB3_CONTEXT_EVENT	    ((TYP_FAC_Mot_mmg_srvr << 16) | 0x0029)
#define MMGC_CUSTOM_STEP_EXCEPTION_EVENT ((TYP_FAC_Mot_mmg_srvr << 16) | 0x0030)


//
// Includes
//
// Begin local includes
// 
//
// Forward Declarations
//
class mmgCGuiBase;

//
// Class definition - mmgCGuiBase
//

class mmgCGuiBase_MessageMethods
{
public:
    // destructor

    virtual ~mmgCGuiBase_MessageMethods();

    //
    // Virtual method declaration for messages sent to the GUI role.
    //

  //      virtual int RendererReady(const  void*) = 0;
    virtual int SetPromptEvent(const void*) = 0;
    virtual int EnableBackupEvent(const  void*) = 0;
    virtual int EnableCancelEvent(const  void*) = 0;
    virtual int MethodInstalledEvent(const  void*) = 0;
    virtual int SetOptionBtnEvent(const  void*) = 0;
    virtual int MethodCanceledEvent(const  void*) = 0;
    virtual int ModeStateChangeEvent(const  void*) = 0;
    virtual int MethodSuspendEvent(const  void*) = 0;
    virtual int MethodResumeEvent(const  void*) = 0;
    virtual int ExceptionDetectedEvent(const void*) = 0;
    virtual int SetButtonStateEvent(const  void*) = 0;
    virtual int LockGuiEvent(const void*) = 0;
    virtual int UnlockGuiEvent(const void*) = 0;
    virtual int CommitDataEvent(const  void*) = 0;
    virtual int MethodResetEvent(const  void*) = 0;
    virtual int PickValuesEvent(const   void*) = 0;
    virtual int CustomStepExceptionEvent(const   void*) = 0;
    virtual int SetMB3InstallerEvent(const void*) = 0;
    virtual int SuspendMB3InstallerEvent(const void*) = 0;
    virtual int ResumeMB3InstallerEvent(const void*) = 0;
    virtual int SetMB3ContextEvent(const void*) = 0;

protected:

    //  constructor used by inherited classes-Consumer Client/Server Base

    mmgCGuiBase_MessageMethods();

private:

    // copy and assignment not provided
    mmgCGuiBase_MessageMethods(const mmgCGuiBase_MessageMethods&);

    mmgCGuiBase_MessageMethods& operator=(const mmgCGuiBase_MessageMethods&);
};

class mmgCGuiBase_ReturnMethods
{
public:

    // destructor

    virtual ~mmgCGuiBase_ReturnMethods();

protected:

    //  constructor used by inherited classes-Consumer Client/Server Base
    mmgCGuiBase_ReturnMethods();

private:

    // copy and assignment not provided

    mmgCGuiBase_ReturnMethods(const mmgCGuiBase_ReturnMethods&);

    mmgCGuiBase_ReturnMethods& operator = (const mmgCGuiBase_ReturnMethods&);
};

class mmgCGuiBase
{
    //  Really above classes should be nested in here.  However due to
    //  virtual inheritance of nested classes this was not possible.

};

#endif /*mmgCGuiBase_h*/