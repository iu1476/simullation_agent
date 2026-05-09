/* -*- mode: c++ -*- */
#ifndef visGFrameForm_h
#define visGFrameForm_h

//
// SECTION: System includes
//

//
// Begin local includes 
//
#include <SAMForm.h>

//
// SECTION: Forward declarations
//
class visGFrameDB;
class SAMGuiObjectManager;
class SAMGuiCommand;
class SAMIntKeyword;
class SAMTupleKeyword;

//
// SECTION: Class definition
//

class visGFrameForm : public SAMForm
{
    friend class visGFrameDB;
    Q_OBJECT
public:
    // Constructors and destructor
    visGFrameForm(SAMGuiObjectManager& owner);
    ~visGFrameForm();

    /// Constructs the associated dialog.
    virtual SAMDialog* getFirstDialog();
    /*
public slots:
    void onCmdProbeCheck();
    */
public:

    /// Sends the given command string (which can contain multiple commands,
    /// separated by command delimiters).
    virtual void sendCommandString(
        const QString& command,        ///< Command string.
        bool writeToReplay = true,    ///< TRUE if commands should be written to the replay file; FALSE if not.
        bool writeToJournal = false    ///< TRUE if commands should be written to the journal file; FALSE if not.
    );

    /// Reimplement so real keywords can be set and dummy ones deactivated.
    QString getCommandString();

private:

    // ODB display setFrame command
    SAMGuiCommand* setFrameCmd;
    SAMIntKeyword* stepKw;	///< Real keywords index of selected row.
    SAMIntKeyword* frameKw;	///< Real keywords index of selected row.

    // Variable selector dialog box
    visGFrameDB* dialog;

    // Copy constructor and operators with no definitions:
    visGFrameForm(const visGFrameForm&);
    visGFrameForm& operator=(const visGFrameForm&);

    QString cmdStr;
    QString userStepLabel;
};

#endif  // #ifdef visGFrameForm_h