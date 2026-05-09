/* -*- mode: c++ -*- */
#ifndef SAMForm_h
#define SAMForm_h


// Begin local includes
#include <SQTIAPI.h>
#include <SAMGuiMode.h>

/**
 *  This class is the abstract base class for forms.
 */
class SQTIAPI SAMForm : public SAMGuiMode
{
    Q_OBJECT
public:

    /// Constructor.
    ///< Owner (a module or a toolset) of the form.
    SAMForm(SAMGuiObjectManager* owner);

    /// Destructor.
    virtual ~SAMForm();

private:

    /// Undefined copy constructor (this class has no copy semantics).
    SAMForm(const SAMForm&);

    /// Undefined assignment operator (this class has no copy semantics).
    SAMForm& operator=(const SAMForm&);

public:

    /// Performs the necessary tasks when the form is activated.
    virtual void activate();

    /// Performs the necessary tasks when the form is committed.
    virtual int commit();

    /// Used to get the next dialog box in the mode.
    virtual int continueMode();

    
    /// Requests a cancellation of the form. When the cancel operation
    /// completes, successfully or not, the target will be sent the given
    /// message. The message data pointer will be non-zero for successful cancellation
    /// and zero if the cancel operation was abandoned for some purpose.
    virtual void cancel(
        QObject* tgt = 0,     ///< Completion message target.
        const char* msg = 0               ///< Completion message ID.
    );

    /// Sets the modal state; if true, dialogs will be posted as modal.
    /// By default the form posts dialogs as non-modal.
    /// 
    ///< true if the form should post dialogs as modal.
    void setModal(bool postModalDialogs)
    {
        postModalDbs = postModalDialogs;
    }

public slots:
    // Message handler for activating the form.
    virtual int onCmdActivate(QObject*, uint, void*);

    // Message handler for suspending the form.
    virtual int onCmdSuspend(QObject*, uint, void*);

    // Message handler for resuming the form.
    virtual int onCmdResume(QObject*, uint, void*);


protected:

    /// Returns the first dialog box to be posted.
    virtual SAMDialog* getFirstDialog() = 0;

    /// Returns the next dialog box to be posted.
    ///< Previous dialog box.
    virtual SAMDialog* getNextDialog(SAMDialog* previousDialog);

    /// Generates commands based on the current state, sends the commands, and
    /// deactivates the form if necessary.  If the commands did not complete
    /// successfully, a dialog box will be posted with an error message.
    virtual bool issueCommands(
        bool writeToReplay = true,    ///< true if commands should be written to the replay file; false if not.
        bool writeToJournal = false    ///< true if commands should be written to the journal file; false if not.
    );

    /// Deactivates the form if the user pressed the OK button of the currently
    /// posted dialog box.  This method is called after the commands are processed
    /// successfully.
    void deactivateIfNeeded();

    // Data members
    bool postModalDbs;   ///< 184, true if the form should post modal dialogs.

};

#endif  // #ifdef afxI_SAMForm_h