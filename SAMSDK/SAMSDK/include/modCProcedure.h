/* -*- mode: c++ -*- */
#ifndef modCProcedure_h
#define modCProcedure_h

//
// Begin Local Includes
//
#include <modCMode.h>
#include <modCStepReceiver.h>
#include <QObjectList>
#include <QString>
#include <cowListString.h>
#include <cowListInt.h>
#include <omuPrimTuple.h>
#include <omuDictIntObjInst.h>

//
// Class definition
//

class modCStrategy;
class modCStep;
class modCDialogStep;
class modCErrorStep;
class StepStack;

class modCProcedure : public modCMode, public modCStepReceiver
{
private:
    // Intentionally suppress generation of copy constructor and 
    // assignment operator.
    modCProcedure(const modCProcedure&);
    modCProcedure& operator=(const modCProcedure&);

public:
    virtual ~modCProcedure();

    //
    //  2 types of option buttons, one as a form installer and one 
    //  as a step dialog created through a callback
    //
    enum OptionType
    {
        NONE = 0, INSTALLER = 1, CB = 2
    };

    enum procType
    {
        NOPROC = 0,
        SUB_PROC = 1,
        NESTED_PROC = 2,
        INTERUPT_PROC = 3,
        VIEW_PROC = 4,
        JRSUB_PROC = 5,
        JRNORMAL_PROC = 6
    };

    enum BailoutType
    {
        BAILOUT_NOTOK = 0,
        BAILOUT_OK = 1,
        BAILOUT_WIP = 10,
        BAILOUT_SAVE = 99
    };

    //
    // Method that are called externally, these are called by the mode
    // manager to change the state of the mode.
    //
    void Install(modCStrategy*, const omuPrimitive*);

    // backup one step in the mode.
    void Backup();

    // cancel the mode Returns
    // returns true : mode cancled
    //         false: mode refuses to cancel.
    void Cancel();

    // Suspend the mode momentarily
    // to allow a mode of a different type to
    // be installed.
    void Suspend();

    // Resume the mode.     
    void Resume();		   

    // inheritted StepReceiver methods
    void StepTerminated(const  modCStep&);
    virtual void StepValueChanged(const  modCStep&);
    void StepAbort(const  modCStep&);
    virtual bool ValidateInput();
    virtual void SuspendOption();
    virtual void ResumeOption();
    virtual void ClearMB3Installers();
    virtual void ResetMB3Installers();

    int CheckPrompt(const QString&);

    //  callback to handle option button activation
    static void OptionDataCB(void*, void*);

    //  callback to handle option 0 button activation for flip flop step
    static void Option2DataCB(void*, void*);

    // gives the mode a chance to
    // react to a cancel befor exiting
    // returns 1 if mode should cancel
    // returns 0 if cancel should be
    // aborted.
    int Bailout(int, QString&);

    // gives the mode a chance to react 
    // to a backup befor starting backup
    // returns 1 if mode can backup
    // returns 0 if backup should be
    // confirmed.
    int BackupOK(int, QString&);

    // method to get the mode context
    modCStrategy* ModeContext()
    {
        return modeContext;
    }

    //
    // Two versions for un/setting the options button in the prompt area.
    // The first creates an installer for a form and attaches it to the 
    // options button. The second will attach a callback in the procedure 
    // which will create a dialog step and when it terminates the Option
    // data hook can be called to get the data from the step.  SetOptions 
    // should be called right before issueing the execute step of the step
    // the options button is associated with.  At present we support four
    // options buttons in the prompt area.  Index 0 is reserved for use by
    // the modes infrastructure in support of the flip flop step.  Developers
    // have  available index 1, 2, or 3. The index number is the first argument
    // to SetPromptOption. The choice of index number is left to the developer.
    // Developers should make sure that they un/set using the same index.
    // This is not enforced through any modes checking
    //
    void setPromptOption(
        int btnNum,
        const QString& formName,
        const QString& optBtnLabel,
        const QString& optAlias
    );
    void setPromptOption(
        int btnNum,
        const QString& formName,
        const QString& optBtnLabel,
        const QString& optAlias,
        const QString& optPrompt,
        omuPrimTuple& dialogData,
        int cancel = 0
    );

    void setPromptOption(
        int btnNum,
        const QString& formName,
        const QString& optBtnLabel,
        const QString& optAlias,
        const QString& optPrompt,
        QObjectList* cmds,
        QObjectList* tgts = 0,
        int cancel = 0
    );

    void UnsetPromptOption(int);

    /* This method should be called prior to execution of the step in your procedure */

    void setMB3Installer(
        procType pt,
        const QString& procName,
        const QString& btnLabel,
        const QString& btnAlias
    );

    void unsetMB3Installer(
        const QString& procName,
        const QString& btnLabel
    );
    // Virtual Method to allow procedures to define PreChecks before 
    //InstallHook. Returns false and populates cowstring if prechecks fail

    virtual bool CheckPreRequisites(QString& errorStr);

protected:
    modCProcedure(bool _removeBtns = false);
    modCProcedure(const modCModePreReq& pr, bool _removeBtns = false);
    //
    // template methods. Hooks for derived procedures to augment the
    // behavior of the install, cancel, suspend methods.
    //
    virtual void BackupHook(const  modCStep& CurrentStep);
    virtual void CancelHook(const  modCStep& CurrentStep);
    virtual void SuspendHook(const modCStep& CurrentStep);
    virtual void ResumeHook(const  modCStep& CurrentStep);
    virtual void OptionDataHook(const  modCStep& CurrentStep);
    virtual void ValueChangedHook(const  modCStep& CurrentStep);

    virtual void AddSpecialOptions() {};
    virtual void removeSpecialOptions() {}

    // Gives the mode a chance to react to a cancel before exiting.
    // Returns one of the BAILOUT_TYPE enumerations. String written
    // to outConfirmationMsg will be shown in the warning dialog.
    virtual int CancelOKHook(int unsavedGuiData, QString& outConfirmationMsg);

    // Gives the mode a chance to react to a backup before starting backup.
    // Returns one of the BAILOUT_TYPE enumerations. String written
    // to outConfirmationMsg will be shown in the warning dialog.
    virtual int BackupOKHook(int unsavedGuiData, QString& outConfirmationMsg);

    // 
    // The StepTerminatedHook method is the meat of the procedure.
    // Derived procedures implement this method to sequence the 
    // Steps in the method. When a Step is terminated the step
    // will call this method to announce that it is done. 
    // The procedure will then decide what to do next.
    //
    virtual void StepTerminatedHook(const modCStep&) = 0;

    //  Mb2Hook can be called by a step when Mb2 is entered.  The default
    //  is to do nothing but it can be redefined in a derived procedure

    virtual void StepAbortHook(const  modCStep& CurrentStep);

    //
    // Methods which are called internally. Derived classes use these 
    // methods to modify the state of the mode.
    void EndMode();                // End the the mode sucessfully. 
    //
    //Mthd to check first step
    virtual bool FirstStep(const modCStep&);

    //Mthd to check active state
    bool IsActive() { return state == ACTIVE; };

    // method to set clear highlight flag 
    // flag defaults to true on construction
    void SetClearHighlightsOnCancel(bool f) { clearHighlightsOnCancel = f; }

    /// Display an error dialog containing the error message.
    /// The default is to end the procedure but if endTheMode is false,
    /// the procedure will backup to do the last step by default.
    void showStepErrorDialog(
        const QString& errorMsg,
        bool endTheMode = true,
        int backupAmount = 1);

    /// Allow derived procedures to cleanup from errors if necessary.
    virtual void onError(const  modCStep& stepWithError, bool modeIsEnding);

    // Step to execute
    void ExecuteStep(modCStep*, bool enableX = true, bool enableB = true);

    void CancelStep();		   // Cancel the current step.
    void ClearStepStk();	   // Clr the step stk used before looping back
    void PopStepStk();	           // Pop the top of the step stack.
    int  StepStkDepth();      // return the depth of the stack

    int  CurrentSeq();          // return sequence# of current step
    void Repeat();		// Re-DO the current step. 
                // The current step is removed from the
                // step stack and the step is re-Executed.
    //
    // The strategy provides the interface to allow the procudure to
    // talk to the rest of the application. Derived procedures should 
    // call methods on this object to issue commands, and queries, etc.
    // The strategy connects the procedure to  the mode manager. Avoids 
    // an depend between the particular manager, allows
    // mode to be installed either in the Kernel or gui.
    //
    modCStrategy* modeContext; // 56, 7
    bool removeBtns; // 64
    modCStep* currentStep; // 72, 9
private:
    //
    // Step Stack: Keeps track of the sequence in which the steps were
    // executed which allows  the user to backup.  
    // It also keeps track of the option information at the time the step is
    // executed so that it can be recreated when backing up.
    //
    StepStack* stepStack; // 80, 10

    bool clearHighlightsOnCancel; // 88


    QString prompt; // 96, 12; 104, 13

    //  option button information.  The option name and label is stored for
    //  each option button.  Also, the type of option must be kept, as well as
    //  the cancel flag.  
    cowListString optionName; // 112
    cowListString optionLabel; // 144
    cowListString optionPrompt; // 176
    cowListString optionAlias; // 208
    cowListInt optionActive; // 240
    cowListInt cancel; // 272

    //  MB3 button information.  The procedure name and btn label is stored for
    //  each MB3 button.  Also, the type of procedure must be kept.  
    cowListString mb3ProcNames; // 304
    cowListString mb3ProcLabels; // 336
    cowListString mb3ProcAliases; // 368
    cowListInt mb3ProcTypes; // 400

    //  Since each option button could have a dialog step associated with it,
    //  must keep track of dialog steps and dialog values.
    //  Hard-code number of option buttons. This should match number 
    //  gcm_MainWindow uses to construct prompt area.
    enum { numOptions = 4 };

    modCDialogStep* dialogStep[numOptions]; // 432, 440, 448, 456
    omuPrimTuple initValues[numOptions]; // 464 option dialog box initial data
    omuPrimTuple stepValues[numOptions]; // 1104 option dialog box data
    QObjectList* cmds[numOptions]; // 1744, 218; 1752, 219; 1760; 220; 1768, 221
    QObjectList* tgts[numOptions]; // 1776, 222; 1784, 223; 1792, 224; 1780; 225

    enum { INACTIVE, ACTIVE, SUSPENDED } state; // 1808, 452

    modCErrorStep* errorStep; // 1816, 227
    int backupAmount; // 1824, 456
    bool endTheMode; // 1828
    modCStep* stepWithError; // 1832, 229
};

#endif  // #ifdef modCProcedure_h