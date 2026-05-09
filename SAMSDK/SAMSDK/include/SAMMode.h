/* -*- mode: c++ -*- */
#ifndef SAMMode_h
#define SAMMode_h


// Begin local includes
#include <SQTCAPI.h>
#include <QObject>
#include <QObjectList>


// Forward declarations
class SAMCommand;


/**
 *  This class is the base class for modes.
 */
class SQTCAPI SAMMode : public QObject
{
    Q_OBJECT

public:

    /// Constructor.
    SAMMode();

    /// Destructor.
    virtual ~SAMMode();

public:
    enum
    {
        ID_ACTIVATE = 0,     ///< Activates the mode.
        ID_COMMIT,           ///< Commits the mode.
        ID_CANCEL,           ///< Cancels the mode.
        ID_DEACTIVATE,       ///< Deactivates the mode.
        ID_GET_NEXT,         ///< Gets the next step/dialog box.
        ID_RESUME,           ///< Resumes the mode.
        ID_SET_DEFAULTS,     ///< Sets defaults.
        ID_SUSPEND,          ///< Suspends the mode.
        ID_CMD_ACTIVATED,    ///< Indicates that a command is activated.
        ID_CMD_DEACTIVATED,  ///< Indicates that a command is deactivated.
        ID_CMD_MODIFIED,     ///< Indicates that a command is modified.
        ID_LAST
    };

public:

    /// Returns TRUE if the mode is active.
    bool isActive() { return active; }

    /// Returns the number of commands associated with the mode.
    int getNumCommands() const { return commands.size(); }

    /// Returns the command at the given index (returns 0 if the index is
    /// out-of-bounds).
    /// 
    /// ///< Command index (0-based).
    SAMCommand* getCommand(int index) const;

public slots:
    // Message handler for activating the mode.
    int onCmdActivate(QObject*, uint, void*);

    // Message handler for performing necessary actions when the mode is
    // committed.
    int onCmdCommit();

    // Message handler for deactivating the mode.
    int onCmdDeactivate(QObject*, uint, void*);

public:
    // Adds the given command to the command list of the mode (called by the
    // command object).
    ///< Command processed by the mode.
    virtual void i_addCommand(SAMCommand* command);

    // Removes the given command from the command list of the mode (called by
    // the command object destructor).

    ///< Command processed by the mode.
    virtual void i_removeCommand(SAMCommand* command);

protected:

    bool       active;                /// 8, 8< TRUE if the mode is active.
    QObjectList commands;              ///< 16, Commands processed by the mode.
};


#endif  // #ifdef afxC_SAMMode_h