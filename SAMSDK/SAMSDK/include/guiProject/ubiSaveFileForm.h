/* -*- mode: c++ -*- */
#ifndef ubiSaveFileForm_h
#define ubiSaveFileForm_h

// Begin local includes
#include <SAMForm.h>
// End local includes

// Forward declarations
class SAMFileDialog;
class SAMGuiCommand; 
class SAMStringKeyword;

class ubiSaveFileForm : public SAMForm
{
    Q_OBJECT

public slots:

    void onCmdDoSave(int btnIdx);

public:

    /// Constructor.
    ubiSaveFileForm(
        SAMGuiObjectManager* owner,     ///< Owner widget
        QObject* target = NULL,        ///< Message target.
        QByteArray msg = ""            ///< Message ID.
    );

    /// Destructor.
    ~ubiSaveFileForm();

    /// Deactivates this form and notifies the target.
    void deactivate();

    /// Sets the target to be notified upon completion. The value
    /// of the data pointer will be non-zero if commands have been
    /// successfully issued, and NULL otherwise.
    void setTarget(QObject* target) { m_target = target; }

    /// Sets the message ID to be sent to the target.
    void setSelector(QByteArray msg) { m_message = msg; }

protected:
    /// Constructs the associated dialog.
    SAMDialog* getFirstDialog();

    /// Checks for file overwrite.
    bool doCustomChecks();

    /// Issues commands and remembers the outcome.
    bool issueCommands(bool writeToReplay = true, bool writeToJournal = false);

    // Updates the MRU file list in the file toolset.
    void doCustomTasks();

protected:

    /// Data members
    SAMGuiCommand* m_saveAsCmd;   // 192, 24 ///< mdb.saveAs()
    SAMStringKeyword* m_pathNameKwd; // 200, 25 ///< Path name keyword.

    bool m_issued;      // 208, ///< true if command sent successfully
    ///< false if cancelled
    QObject* m_target; // 216, 27
    QByteArray m_message; // 224, 56

    SAMFileDialog* m_fileSelDb; // 232, 29

private:

    bool m_tryIssue;   // 240, ///< true when calling base issueCommands
};


#endif  // ubiSaveFileForm_h
