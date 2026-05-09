/* -*- mode: c++ -*- */
#ifndef SAMGuiMode_h
#define SAMGuiMode_h


// Begin local includes

#include <SQTIAPI.h>
#include <SAMMode.h>
#include <cowMapString2String.h>

// Forward declarations

class QTimer;
class SAMDialog;
class SAMCommand;
class SAMGuiCommand;
class SAMGuiObjectManager;
class nexException;

/**
 *  This class is the abstract base class for modes.
 */
class SQTIAPI SAMGuiMode : public SAMMode
{
    Q_OBJECT

public:
    /// Constructor.
    ///< Owner (a module or a toolset) of the mode.
    SAMGuiMode(SAMGuiObjectManager* owner);

    /// Destructor.
    virtual ~SAMGuiMode();

public:
    enum
    {
        ID_DESTROY_DIALOGS = SAMMode::ID_LAST,  ///< Used to destroy dialogs.
        ID_HANDLE_BAILOUT,                      ///< Used to handle bailout.
        ID_LAST
    };

private:

    /// Undefined copy constructor (this class has no copy semantics).
    SAMGuiMode(const  SAMGuiMode&);

    /// Undefined assignment operator (this class has no copy semantics).
    SAMGuiMode& operator=(const  SAMGuiMode&);

public:
    /// Returns the mode's owner (a module or a tool set).
    SAMGuiObjectManager* getOwner() const { return modeOwner; }

    /// Performs the necessary tasks when the mode is activated.
    virtual void activate();

    /// Performs the necessary tasks when the mode is deactivated.
    virtual void deactivate();

    /// Performs the necessary tasks when a dialog box of the mode commits.
    virtual int commit() = 0;

    /// Virtual method that must be defined in the derived class--used
    /// to get the next dialog box or step in the mode.
    virtual int continueMode() = 0;

    
    /// Requests a cancellation of the mode. When the cancel operation
    /// completes, successfully or not, the target will be sent the given
    /// message. The message data pointer will be non-zero for successful cancellation
    /// and zero if the cancel operation was abandoned for some purpose.
    virtual void cancel(
        QObject* tgt = 0,   ///< Completion message target.
        const char* msg = 0      ///< Completion message ID.
    );

    /// Sets the mode's name.
    void setModeName(const QString& name) { modeName = name; }

    /// Returns the mode's name.
    QString getModeName() const;

    /// Returns the dialog box currently posted by the mode (may be NULL).
    SAMDialog* getCurrentDialog() const { return currentDb; }

    /// Returns true if the object is one of the mode's keywords.
    bool isKeyword(QObject* object) const;

    /// Method indicating if the dialog box should be cancelled if the context changes
    /// (for example, if the user opens a new database); the base class implementation
    /// returns True indicating it is OK to cancel the mode, derived classes can overwrite
    /// this method and return False to prevent the mode from being canceled during a context change.
    virtual bool okToCancel();

public slots:
    // Message handler for activating the mode.
    int onCmdActivate(QObject*, uint, void*);

    // Message handler for deactivating the mode.
    int onCmdDeactivate(QObject*, uint, void*);

    // Message handler for cancelling the mode.
    int onCmdCancel(QObject*, uint, void*);

    // Message handler for continueing the mode (typically after the user
    // presses the Continue button in the current dialog box).
    virtual int onCmdGetNext(int);

    // Message handler for handling the user bailout choice.
    int onCmdHandleBailout(void*);

    // Message handler for performing necessary actions after the user commits
    // the data of the current dialog box (typically by pressing the OK or the
    // Apply button).  The handler returns 1 if no errors are detected.
    virtual int onCmdCommit(int);

    // Message handler for querying the default values objects and setting the
    // keywords of active commands to the values accordingly.
    int onCmdSetDefaults();

    // Message handler for registering a query for the command that was just
    // activated.
    int onCmdCmdActivated(void*);

    // Message handler for unregistering a query for the command that was just
    // deactivated.
    int onCmdCmdDeactivated(void*);

    // Message handler for registering a new query for the command whose
    // contents was just modified.
    int onCmdCmdModified(void*);

    // Message handler for deleting the associated dialogs after the mode is
    // deactivated.
    void onChrDestroyDialogs();

public:
    // Adds the given command to the mode (called by the AFXGuiCommand object).
    virtual void i_addCommand(
        SAMCommand* command             ///< Command processed by the mode.
    );

    // Removes the given command from the command list of the mode (called by
    // the command object destructor).
    virtual void i_removeCommand(
        SAMCommand* command             ///< Command processed by the mode.
    );

    // Sets the command delivery proxy that will send commands for modes
    // (called by the high-level GUI infrastructure object).

    ///< Command delivery proxy.
    static void i_setCommandDeliveryProxy(QObject* proxy)
    {
        cmdDeliveryProxy = proxy;
    }

    // Sets the exception poster table that will post error messages.

    ///< Exception poster table
    static void i_setExceptionPosterTable(QObject* posterTable)
    {
        exceptionPosterTable = posterTable;
    }

    // This method is called from the DTOR of AFXDataDialog.
    // Removes the given Data dialog box from the dialog box list. This is needed to handle dialogs
    // destroyed through the destruction of a parent dialog box.  To ensure that this will not
    // be a problem for dialogs deleted through the mode, a new data member will be added
    // to hold a pointer to the dialog box being destroyed in the destroy dialog box loop.
    ///< Data dialog box to be removed from the list.
    void i_removeDialog(SAMDialog* dialog);

    // Mechanism to allow procedure dialog box steps to add the dialogs so they can be deleted.
    void i_addDialog(
        SAMDialog* dialog             ///< Data dialog box to be added to the list.
    );

    // This method is called by the query proxy whenever the command's object
    // changes in kernel.
    void i_onKeywordsUpdated(
        SAMGuiCommand* command        ///< Command for which the query fired.
    )
    {
        onKeywordsUpdated(command);
    }

    // Records the persistent attributes of the given dialog box.
    void recordDialogAttributes(
        SAMDialog* dialog               ///< Dialog box.
    );

    // Set the attributes of the given dialog box from saved preferences.
    void setAttributesForDialog(
        SAMDialog* dialog               ///< Dialog box.
    );

    // If active, records the persistent attributes of the current dialog box (if present).
    void i_recordCurrentDialogAttributes();

    // public data member to access command delivery role for sending commands
    // used by modes and module guis during activation
    static QObject* cmdDeliveryProxy;      ///< Command delivery proxy.

protected:

    /// Registers the defaults object that will be queried when the Defaults
    /// button in the dialog box is pressed.
    void registerDefaultsObject(
        SAMGuiCommand* command,         ///< Command whose keywords to be populated with the defaults object values.
        const QString& objectName      ///< Name of defaults object to be queried.
    );

    /// Checks whether commands and any other targets are correctly
    /// set up. If this function fails, the mode will post an error dialog box
    /// and log an error message to the standard error. This function
    /// is invoked just after the mode is activated and should be implemented
    /// in modes that receive their commands from somewhere else: such
    /// as procedure forms.
    virtual bool verifyCommandsAndTargets(); // 112, 14

    /// Checks whether keywords of active commands contain valid data and, if
    /// not, posts a dialog box with an error message.
    virtual bool verifyKeywordValues(); // 120, 15

    /// Checks whether keywords of active commands for the current dialog box
    /// contain valid data and, if not, posts a dialog box with an error message.
    virtual bool verifyCurrentKeywordValues(); // 128, 16

    /// Posts a dialog box with an error message for the given exception thrown by
    /// a keyword during data validation.
    void handleKeywordException(
        const nexException& exc        ///< Exception.
    );

    /// This class provides an empty implementation of this method; the derived
    /// class should redefine this method to perform its specific verifications
    /// on the user input.
    virtual bool doCustomChecks(); // 136, 17

    /// Generates commands based on the current state, sends the commands, and
    /// deactivates the mode if necessary.  If the commands did not complete
    /// successfully, a dialog box will be posted with an error message.
    virtual bool issueCommands(
        bool writeToReplay = true,    ///< true if commands should be written to the replay file; false if not.
        bool writeToJournal = false   ///< true if commands should be written to the journal file; false if not.
    ); // 144, 18

    /// Returns a string containing a list of commands generated by each
    /// command associated with the mode.
    virtual QString getCommandString(); // 152, 19

    /// Sends the given command string (which can contain multiple commands,
    /// separated by command delimiters).
    virtual void sendCommandString(
        const QString& command,        ///< Command string.
        bool writeToReplay = true,    ///< true if commands should be written to the replay file; false if not.
        bool writeToJournal = false   ///< true if commands should be written to the journal file; false if not.
    ); // 160, 20

    /// Posts a dialog box with an error message for the given exception.  The
    /// derived class should redefine this method if it needs to handle the
    /// exception differently.
    virtual void handleException(
        const nexException& exc        ///< Exception.
    ); // 168, 21

    /// This class provides an empty implementation of this method, which is
    /// called after the commands are processed successfully.  The derived
    /// class should redefine this method to perform its specific tasks such as
    /// writing a confirmation message to the main window.
    virtual void doCustomTasks(); // 176, 22

    
    /// Returns the ID of the button that the user pressed in the currently
    /// posted dialog box.
    int getPressedButtonId() const { return pressedButtonId; }
    
    /// Destroys the associated dialogs when the mode is deactivated.
    /// The exact behavior of this function is controlled by the return
    /// value of dialog box's getDeactivateAction() method.
    virtual void destroyDialogs(); // 184, 23

    /// Verifies each active command associated with the mode and throws an
    /// exception if any command contains keywords with invalid data.
    void verify() const;

    /// Hook method called whenever the command's object changes in Kernel.
    /// By default this function does nothing.
    virtual void onKeywordsUpdated(
        SAMGuiCommand* command          ///< Command for which the query fired.
    ); // 192, 24

    /// Registers queries with the GUI infrastructure for the mode's active
    /// commands and unregisters queries for the inactive ones.
    void registerQueries();

    /// Unregisters queries with the GUI infrastructure for all the mode's
    /// commands.
    void unregisterAllQueries();

    /// Unregisters queries and deletes all the associated proxies.
    void removeAllProxies();

    /// Prints an error message to the standard error.
    void printErrorMessage(
        const QString& detail,         ///< Detailed information.
        const QString& file,           ///< Source file name with offending code.
        int line                      ///< Line number in the source.
    ) const;

    // Data members

    SAMGuiObjectManager* modeOwner;    ///< 40, 5,  Owner (a module or a toolset) of the mode.
    SAMDialog* currentDb;              ///< 48, 6, Mode's current dialog box (may be null)
    SAMDialog* dbBeingDeleted;         ///< 56, 7, Dialog box being deleted in destroy dialog box loop.
    // QObjectList dialogs;        ///< 64, 8, Dialog boxes used by the mode.
    
    int pressedButtonId;///< 88, 22 ID of the action button pressed by the user.
    
    QObjectList regularObjProxies;     ///< 96, Query proxies used for regular objects.
    QObjectList defaultObjProxies;     ///< 120, Query proxies used for defaults objects.

    QObject* cancelTarget; // 144, 18
    
    QByteArray cancelMessage;
   
    static QObject* exceptionPosterTable;  ///< Exception poster table.

private:

    // Data members
    // int choreId; // use qtimer to replace chore
    // QTimer* destroyDlgsChore; ///< 160, 80 Chore that destroys dialogs.
    QString     modeName; // 168
};


#endif  // #ifdef afxI_ SAMGuiMode_h