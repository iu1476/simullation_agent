/* -*- mode: c++ -*- */
#ifndef mmgGProcedure_h
#define mmgGProcedure_h

//
// Begin Local Includes
//
#include <SAMGuiMode.h>
#include <modCProcedure.h>
#undef INFINITE

//
// Forward Declarations
//
class SAMGuiObjectManager;
class mmgGModeInstaller;
class mmgGStep;
class mmgGPickStep;
class mmgGEditSketchStep;
class mmgGCreateSketchStep;
class sesCPickGC;


//
// Class definition
//

/**
 *  This class provides the basis for writing procedures.
 */

class mmgGProcedure : public SAMGuiMode, public modCProcedure
{
    Q_OBJECT

private:

    /// Undefined copy constructor (this class has no copy semantics).
    mmgGProcedure(const mmgGProcedure&);

    /// Undefined assignment operator (this class has no copy semantics).
    mmgGProcedure& operator=(const mmgGProcedure&);

public:

    /// Flags for the pick depth.
    enum pickDepthEnum 
    {
        CLOSEST,   ///< Only pick the entity closest to the screen.
        INFINITE   ///< Pick entities at any depth.
    };

    /// Flags for the pick scope.
    enum pickScopeEnum 
    {
        INTERIOR,   ///< Pick only interior entities.
        EXTERIOR,    ///< Pick only exterior entities.
        ALL          ///< Pick all entities.
    };

    /// Flags for the drag shape.
    enum dragShapeEnum 
    {
        RECTANGLE,   ///< Use rectangular drag shape.
        CIRCLE,  ///< Use circular drag shape.
        POLYGON  ///< Use polygonal drag shape.
    };

    /// Flags for the drag scope.
    enum dragScopeEnum 
    {
        INSIDE,            ///< Pick entities inside the drag shape only.
        INSIDE_CROSSING,   ///< Pick entities inside and crossing the drag shape.
        CROSSING,          ///< Pick entities crossing the drag shape only.
        OUTSIDE_CROSSING,  ///< Pick entities outside and crossing the drag shape.
        OUTSIDE            ///< Pick entities outside the drag shape only.
    };

    /// Message ID's.
    enum
    {
        ID_HANDLE_2BTN_BAILOUT = SAMGuiMode::ID_LAST,  ///< ID for handling bailout.
        ID_BACKUP,                                     ///< ID for the backup button.
        ID_LAST
    };

    /// Flags for the activate action.
    enum typeEnum 
    {
        NORMAL,			///< Cancel the currently running procedure (default).
        SUBPROCEDURE		///< Suspend the currently running procedure.
    };

    /// Destructor.
    virtual ~mmgGProcedure();

    /// Constructor.
    ///< Owner (a module or a toolset) of the procedure.
    mmgGProcedure(
        SAMGuiObjectManager* owner,
        typeEnum type = NORMAL
    );

    void Cancel();
    virtual int CancelOKHook(int unsavedGuiData, QString& outConfirmationMsg);
    virtual void StepTerminatedHook(const modCStep& CurrentStep ///< Step
    );
    virtual void InstallHook(const omuPrimitive*);
    virtual void ValueChangedHook(const modCStep& CurrentStep ///< Step
    );
    virtual int  BackupOKHook();
    virtual int  BailoutHook();
    virtual void CancelHook(const modCStep& CurrentStep);
    virtual void SuspendHook(const modCStep& CurrentStep);
    virtual void ResumeHook(const modCStep& CurrentStep);
    virtual void BackupHook(const modCStep& CurrentStep);

    /// Returns the number of steps in the step stack.
    int getNumSteps() { return StepStkDepth(); }

    /// Returns the next step to be executed; if zero is returned the procedure will process its commands.
    virtual mmgGStep* getNextStep(mmgGStep* previousStep);

    /// Returns the first step to be executed in the procedure.
    virtual mmgGStep* getFirstStep() = 0;

    /// Returns the step to which the procedure should loop back after processing its commands;
    /// if zero is returned (the default behavior) the procedure will not loop.
    virtual mmgGStep* getLoopStep();

    /// Method to handle processing of an empty pick step.
    /// Default is to end the mode.
    virtual void emptyPickStep(const  modCStep& PickStep); ///< Step

    /// Called when a procedure's step changes in value.
    virtual void onValueChanged();

    /// Called when a procedure suspends.
    virtual void onSuspend();

    /// Called when a procedure resumes.
    virtual void onResume();

    /// Called when a procedure cancels.
    virtual void onCancel();

    /// Called when a procedure backs up a step.
    virtual void onBackup();

    /// Returns 1 if ok to backup else returns 0.
    virtual int checkBackup();

    /// Returns BAILOUT_NOTOK, BAILOUT_OK, BAILOUT_WIP (writes to the message area),
    /// or BAILOUT_SAVE (use the 3 button save dialog box).
    virtual int checkCancel();

    /// Sets the selection options to be used for picking.
    void setSelectionOptions(
        pickDepthEnum pickDepth = CLOSEST,          ///< Depth into the screen of picking.
        pickScopeEnum pickScope = ALL,              ///< Entity type.
        dragShapeEnum dragShape = RECTANGLE,        ///< Drag-window shape.
        dragScopeEnum dragScope = INSIDE_CROSSING,  ///< Drag-window scope.
        bool isoLines = true                        ///< If true, show isolines on surfaces.
    );

public slots:
    /// Message handler for handling the user 3 button bailout choice.
    int onCmdHandleBailout(
        QObject* sender, ///< Sender.
        uint sel,   ///< Selector.
        void* ptr         ///< Data.
    );

    /// Message handler for handling the user 2 button bailout choice.
    int onCmdHandle2BtnBailout(
        QObject* sender, ///< Sender.
        uint sel,   ///< Selector.
        void* ptr         ///< Data.
    );

    /// Message handler for handling backup button activation.
    int onCmdBackup(
        QObject* sender, ///< Sender.
        uint sel,   ///< Selector.
        void* ptr         ///< Data.
    );

public:
    /// Activates the mode.
    virtual void activate();

    /// deactivates the mode.
    virtual void deactivate();

    /// Commits the procedure when the current dialog box calls either done or value changed.
    virtual int commit();

    /// Used to get the next step in the mode.
    virtual int continueMode();

    /// Tries to cancel the procedure depending on checkCancel results.
    virtual void cancel(
        QObject* tgt = NULL,   ///< Completion message target.
        uint msg = 0      ///< Completion message ID.
    );

    /// Sets the current dialog box of the mode.  Procedures will have this set by AFXDialogStep.
    ///< Dialog box.
    void setCurrentDb(SAMDialog* db) 
    {
        currentDb = db;
    }

    /// Returns the current step.
    mmgGStep* getCurrentStep() { return (mmgGStep*)currentStep; }

    /// This method is called if an error occurs while issueing commands.
    /// It can be reimplemented in derived classes to perform special error handling.
    virtual void handleException(
        const nexException& exc  ///< Exception.
    );

    // For AFXDialogSteps, returns the base class implementation;
    // For AFXPickSteps, does nothing.
    virtual bool verifyCurrentKeywordValues();

    /** @name For Internal Use Only */
    //@{
        /// Returns the pick context.  Pick steps will call this, but only the first one
        /// will use this to set the selection options for the entire procedure.
        /// The remaining pick steps will create their own context.
        /// The first pick step will be responsible for deleting the pick context returned.
    sesCPickGC* i_getPickContext(mmgGPickStep*);

    void i_setEditSketchStep(mmgGEditSketchStep*);
    void i_setCreateSketchStep(mmgGCreateSketchStep*);
    void i_setCurrentPickStep(mmgGPickStep* step) { usingPickStep = step; }
    mmgGPickStep* i_getCurrentPickStep() { return usingPickStep; }
    //@}

private:
    /// Issues commands and deactivates the mode.
    void allDone();
    void cleanup();

    mmgGModeInstaller* installer; // 2032, 254
    SAMGuiObjectManager* procOwner; // 2040, 255 ///< Owner (a module or a toolset) of the procedure.
    bool inBackup; // 2048
    bool modeWasCommitted; // 2049
    bool procCanceled; // 2050
    sesCPickGC* pickContext; ///< 2056, 257 Hold procedure's selection settings
    mmgGPickStep* usingPickStep; // 2064, 258
    mmgGStep* usingSketchStep; // 2072, 259
    typeEnum procType; // 2080, 520
};
#endif  // #ifdef mmgGProcedure