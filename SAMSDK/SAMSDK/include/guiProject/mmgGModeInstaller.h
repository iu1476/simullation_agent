/* -*- mode: c++ -*- */
#ifndef mmgGModeInstaller_h
#define mmgGModeInstaller_h


//
// Begin Local Includes
//
#include <QObject>
#include <QString>
#include <omnSimpleCallback.h>

//
// Forward Declarations
//
class modGMode;
class SAMProcedureForm;
class modGStepForm;
class modCMode;
class modCStrategy;
class mmgGModeStack;
class mmgGChoiceMethodImpl;
class mmgGModeInstaller;
class omuPrimitive;

typedef omnSimpleCallback<mmgGModeInstaller> mmgGInstallerCancelModeCB;

//
// Class definition
//

class mmgGModeInstaller : public QObject
{
    Q_OBJECT
public:
    friend class mmgGModeStack;
    friend class mmgGStrategy;
    friend class mmgGChoiceMethodImpl;
    friend class mmgGDialogMethodImpl;
	friend class gfwManagementFunctions;

public:
    // Typedefs, enum, and structs:

    typedef void (*installProcedureCBtype)(   // callback procedure type
        void*,	              //   this pointer
        void*,	              //   installer pointer
        omuPrimitive*&         //   callback data
        );

    typedef void (*termProcedureCBtype)(   // callback procedure type
        void*,	              //   this pointer
        void*	              //   installer pointer
        );

    enum InstallBehaviour 
    {
        NORMAL_STACKING,
        CANCEL_ALL_PROCEDURES,
        CANCEL_ALL_PROCEDURES_AND_FORMS
    };

    enum ModeTypeEnm 
    {
        NORMAL_PROCEDURE = 0,
        CANVAS_PROCEDURE,
        VIEW_PROCEDURE,
        SUB_PROCEDURE,
        INTERUPT_PROCEDURE,
        NESTED_PROCEDURE,
        CANVAS_VIEWPORT_PROCEDURE,
        JRSUB_PROCEDURE,
        JRNORMAL_PROCEDURE,
        FORM,
        MANIPULATABLE_OBJECT
    };

    enum  InstalledStateEnm 
    {
        UNINSTALLED = 0,
        INSTALLED,
        TERMINATED,
        CANCELLED,
        CANCELREQ
    };

    // new enum to specify special management of modes
    // currently there is just an enum to suspend rather than cancel
    // during cancel all procs done for change in viewport currency
    enum managementEnm 
    {
        SUSPEND_NOT_CANCEL = 0,
        NORMAL_HANDLING
    };

    // Constructorsusing a name and a type and supplying callback for 
    // getting installation data to be passed to procedure through install hook
    // management enum allows a procedure to specify it should suspend
    // rather than cancel during cancel for currency changes.  It will
    // resume once viewport becomes current again
    mmgGModeInstaller(
        const QString& name,          // name of the mode
        ModeTypeEnm type,	   // type of the mode
        installProcedureCBtype _cb = 0,// callback called to get install data
        void* _clientData = 0,        // this ptr passed to cb
        termProcedureCBtype _cb2 = 0,// callback called on termination
        void* _clientData2 = 0,   // this ptr passed to termination cb
        managementEnm mng = NORMAL_HANDLING
    );

    virtual ~mmgGModeInstaller();

    //
    // Interface called when the mode is done.
    //
    void ConstructMode();
    void DestroyMode();

    // Suspend the mode momentarily
    // to allow a mode of a different type to
    // be installed.
    virtual void Suspend();

    // Resume the mode.
    virtual void Resume();
    virtual void Cancel(mmgGModeStack*);

    // Backup Interface
    void EnableBackup(bool);
    void EnableCancel(bool);

    void SetButtonState(bool);

    void Highlight();
    void Unhighlight();
    InstalledStateEnm  Installed() const { return installed; }

    // method used by installers created in forms to install themselves on apply
    void SetInstallBehaviour(InstallBehaviour);
    virtual void InstallMe();

    bool BackupEnabled() const { return backupEnabled; }
    bool CancelEnabled() const { return cancelEnabled; }

public slots:
    int onCmdActivate();
    int onCmdActivate(QObject*, uint, void*);
    int onUpdActivate();
    int onCmdFormCancelConfirm(QObject*, uint, void*);
    int onCmdFormSaveConfirm();
    int onCmdInstallerConfirm();

public:
    // data accessors
    ModeTypeEnm getType() const { return type; }	   // type of the mode
    QString getName() const { return name; }             // mode name
    managementEnm getManagement() const { return management; }
    bool isSuspended() const { return modeSuspended; }

protected:
    mmgGModeStack* stack; // 8, 1
    InstalledStateEnm installed; // 16, 4
    void SetInstalledState(InstalledStateEnm state);

    ModeTypeEnm type;	   // 20, 5 type of the mode
    InstallBehaviour installBehaviour; // 24, 6


    //
    // The Mode interface that we are exposing to the Mode Stack
    //
    virtual void ConstructModeHook();
    virtual void DestroyModeHook();

    virtual void Backup();	// backup one step in the mode.

    //
    // Cancel callback. 
    // (implemented here as a convienient connection with the rest of the
    //  gui, but it just as easily be somewhere else)
    static void CancelCB(
        void* clientData,
        void* callData
    );

    static void redXCB(
        void* clientData,
        void* callData
    );

    modGMode* mode; // 32, 4
    modCMode* Mmode; // 40, 5
    installProcedureCBtype installProcedureCB; // 48, 6 cb called to get install data
    void* clientData; // 56, 7 this ptr passed to cb
    termProcedureCBtype termProcedureCB; // 64, 8 cb called on termination
    void* termClientData; // 72, 9 this ptr passed to term cb

    omuPrimitive* modeArguments; // 80, 10 received with ID_ACTIVATE message

    // data and method needed by derived remote installer for cancel/bailout
    // of procedural forms and procedures

    modGStepForm* form;          // 88, 11 form ptr set by dialog impl on execute
    SAMProcedureForm* procForm;   // 96, 12 form ptr set by dialog impl on execute
    bool bailoutCalled;           // 104 flag set when bailout is called
    bool cancelProcedure;         // 105 flag set when cancelling a procedure
    QString name;              // 112, 14; 120, 15 mode name
    bool modeSuspended;			  // 128 flag indicating if mode is suspended
    managementEnm management;	  // 132, 33 management enum for special handling

    int bailoutValue;             // 136, 34 Bailout hook value - enum from procedure
    QString bailoutConfirmStr; // 144, 18; 152, 19 Bailout confirmation string - from procedure

    //  Method to post warning for
    //  procedural cancellations
    void ConfirmFormCancellation();     

    // Mthd to issue wip for bailout = 10
    // instead of posting warning dialog
    void IssueWIP();                     

    //
    //  Cancel method set on forms that are installed through installers 
    //  If cancelling such a form and bailout is not ok a warning dialog
    //  will be posted asking if changes should be saved or not before
    //  canceling.
    //  This is different than the warning for forms used in procedures.
    //  In that case the warning only states that continuing will cause
    //  data to be lost.  If the user says to continue then the procedure
    //  is cancelled.  This provides a uniform interface on cancel whether
    //  the user hits the red X, the cancel on mb3 or cancel on the form.
    //
    static void InstallerCancelCB(void* clientData);

private:

    bool reinstateBackup;   // 160 flag indicating if shouldturn backup back o
    bool reinstateCancel;   // 161 flag indicating if shouldturn cancel back o

    int lockCnt;            // 164, 41 number of times the application is locked
                            // when the bailout dialog is posted.

    //
    // Callback used in gcm_Actions to install modes.
    //
    static void BackupCB(
        void* clientData,
        void* callData
    );

    //
    // result of the cancel all modes callback.
    //
    mmgGInstallerCancelModeCB* cancelCB; // 168, 21
    void CancelComplete(bool);
    mmgGInstallerCancelModeCB* commandCB; // 176, 22
    void CommandComplete(bool);

    //
    //  The following methods are used to post warning dialogs and process
    //  the button actions in the dialog in the event bailout on a form 
    //  returns 0 implying data has changed.  There are two versions one for 
    //  forms installed by installers and one for forms used in procedures.
    //  

    static void FormContinueProc(void*);

    //  Method to set stepform ptr.  Set by dialog impl on execute/resume
    //  reset to 0 on cancel or suspend.  Installer needs to know if installed
    //  mode has a form so it can check form's bailout before starting any
    //  backup/cancel operations.  

    void SetForm(modGStepForm*);
    void SetProcedureForm(SAMProcedureForm*);
    bool formBackup;              // 184 flag indicate backup(not cancel)requested

    bool backupEnabled; // 185
    bool cancelEnabled; // 186
    int operation; // 188, 47

    //  static callback for CancelAllForms
    static void FormCancelCB(void* clientData, bool);

    //
    // Copy constructor and assignment operator with no definitions.
    //
    mmgGModeInstaller(const mmgGModeInstaller&);
    mmgGModeInstaller& operator=(const mmgGModeInstaller&);

};

#endif  // #ifdef mmgGModeInstaller_h