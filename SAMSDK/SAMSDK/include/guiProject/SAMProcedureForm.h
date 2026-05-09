/* -*- mode: c++ -*- */
#ifndef SAMProcedureForm_h
#define SAMProcedureForm_h

// Begin local includes
#include <SQTIAPI.h>

#include <SAMForm.h>

#include <QObject>
#include <QString>

#include <omuPrimTuple.h>


// Forward declarations

class SAMGuiObjectManager;
class SAMTarget;

/**
 *  This class is the abstract base class for procedural forms.
 */
class SQTIAPI SAMProcedureForm : public SAMForm
{
    Q_OBJECT

public:

    /// Constructor.
    ///< Owner (a module or a toolset) of the form.
    SAMProcedureForm(SAMGuiObjectManager* owner);

    /// Destructor.
    ~SAMProcedureForm();

    /// Message handler for performing the necessary actions after the user commits
    /// the data of the current dialog (typically by pressing the OK button).
    /// This method reports to the mode controller done or value changed
    /// based on whether OK or Apply was pressed on the dialog.
    /// The mode controller retieves the commands/targets from the form for
    /// packaging back to the procedure.
    /// The handler returns 1 if no errors are detected.

public slots:
    /// This would either report back done or value changed based on ok or apply
    virtual int onCmdCommit(int);

    /// Message handler that dialogs must call in order to perform immediate processing
    /// (i.e. prior to pressing OK or Apply.)
    /// This in turn will call the controller to handle the value changed.
    void onCmdValueChanged();

    /// Message handler for the prompt area backup button that checks the
    /// dialog bailout and if OK, calls the mode controller to handle the backup
    void onCmdBackup();

    virtual int onCmdGetNext(int);

public:
    /// Returns the number of targets associated with the form.
    int getNumTargets() const { return tgtList.size(); }

    /// Returns the target at the given index (returns 0 if the index is
    /// out-of-bounds).
    SAMTarget* getTarget(
        int index                       ///< Target index (0-based).
    ) const;

    /// Returns the number of procedure commands associated with the form.
    int getNumProcedureCommands() const { return cmdList.size(); }

    /// Returns the procedure command at the given index (returns 0 if the index is
    /// out-of-bounds).
    SAMCommand* getProcedureCommand(
        int index                       ///< Command index (0-based).
    ) const;

    /// Build the user-data tuple which will be sent to the procedure when the
    /// Form is completed
    virtual void packageUserData(const QString& cmd);

    /// on the commit action this method sends the data to the procedure.
    void sendProcedureData(uint buttonId);

    /// Unconditionally deactivates this form.
    virtual void deactivate();

    /// Requests a cancellation of this form and the owner procedure.
    virtual void cancel(
        QObject* tgt = NULL,   ///< Completion message target.
        const char* msg = 0      ///< Completion message ID.
    );

    virtual void Reset(
        const omuPrimTuple& initVals
    );


    /** @name For Internal Use Only */
    //@{
        /// Internal method for setting the form's mode controller.
    void i_setController(QObject* controller, void* data)
    {
        modeController = controller; controllerData = data;
    }

    void i_clearCommandsAndTargets();

    /// Method to set the form's target data.
    void i_setTargets(QObjectList* tgts)
    {
        tgtList = *tgts;
    }

    /// Method to set the form's command data.
    void i_setCommands(QObjectList* cmds)
    {
        cmdList = *cmds;
    }

    ///Return user data that is not cmd/tgt based.
    const omuPrimTuple& i_getUserData() const { return userData; }

    ///Set user data that is not cmd/tgt based.
    void i_setUserData(const omuPrimTuple& data) { userData = data; }

    /// Called by the mode installer when the cancel operation is completed
    /// (successfully or not).
    void i_cancelComplete();

    //@}

protected:

    /// Removes proxies created for commands received from the kernel.
    void removeProcedureCommandProxies();

    // Data Members

    /// Mode infrastructure controller used by the form to report state changes.
    QObject* modeController; // 192, 24
    void* controllerData; // 200, 25

    omuPrimTuple userData;	// 208, 26 ///< User dialog box data (not cmd/tgt based).

private:

    /// Undefined copy constructor (this class has no copy semantics).
    SAMProcedureForm(const SAMProcedureForm&);

    /// Undefined assignment operator (this class has no copy semantics).
    SAMProcedureForm& operator=(const SAMProcedureForm&);

    QObjectList         tgtList;   // 368, List of non command processing targets
    QObjectList         cmdList;   // 392, List of commands received from procedure
    bool               inBackup;   // 416
    bool               inCancel;   // 417
};


#endif  // #ifdef SAMProcedureForm_h