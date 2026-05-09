/* -*- mode: c++ -*- */
#ifndef ubiViewCutManagerForm_h
#define ubiViewCutManagerForm_h


// Begin local includes
#include <SAMForm.h>
// End local includes
// Forward declarations
class SAMGuiCommand;
class SAMStringKeyword;

class ubiViewCutManagerForm : public SAMForm
{
    Q_OBJECT

public:
    friend class ubiViewCutManagerDB;

public:

    /// Constructor.
    ubiViewCutManagerForm(
        SAMGuiObjectManager* owner     // Owner widget
    );

    /// Destructor.
    ~ubiViewCutManagerForm();

private:

    /// Undefined copy constructor (this class has no copy semantics).
    ubiViewCutManagerForm(const ubiViewCutManagerForm&);

    /// Undefined assignment operator (this class has no copy semantics).
    ubiViewCutManagerForm& operator=(const ubiViewCutManagerForm&);

    // Data Members
    SAMGuiCommand* activeClipPlaneCmd;
    SAMStringKeyword* m_clipPlaneKw;

    SAMDialog* m_viewCutManagerDB;
protected:
    /// Constructs the associated dialog.
    SAMDialog* getFirstDialog();

    /// Sends commands and checks whether they completed successfully.
    /// If not, posts a dialog with an error message.
    bool issueCommands(bool writeToReplay = true, bool writeToJournal = false);

    virtual void doCustomTasks();

};


#endif