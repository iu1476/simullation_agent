/* -*- mode: c++ -*- */
#ifndef ubiGraphicsOptionsForm_h
#define ubiGraphicsOptionsForm_h


// Begin local includes
#include <SAMForm.h>
// End local includes
// Forward declarations
class SAMGuiCommand;
class SAMStringKeyword;

class ubiGraphicsOptionsForm : public SAMForm
{
    Q_OBJECT

public:
    friend class ubiGraphicsOptionsDB;

public:

    /// Constructor.
    ubiGraphicsOptionsForm(
        SAMGuiObjectManager* owner     // Owner widget
    );

    /// Destructor.
    ~ubiGraphicsOptionsForm();

private:

    /// Undefined copy constructor (this class has no copy semantics).
    ubiGraphicsOptionsForm(const ubiGraphicsOptionsForm&);

    /// Undefined assignment operator (this class has no copy semantics).
    ubiGraphicsOptionsForm& operator=(const ubiGraphicsOptionsForm&);

    // Data Members
    SAMGuiCommand* setBackgroundColorCmd;
    SAMStringKeyword* m_backgroundColorKw;

    SAMDialog* m_graphicsOptionsDB;
protected:
    /// Constructs the associated dialog.
    SAMDialog* getFirstDialog();

    /// Sends commands and checks whether they completed successfully.
    /// If not, posts a dialog with an error message.
    bool issueCommands(bool writeToReplay = true, bool writeToJournal = false);

    virtual void doCustomTasks();

};


#endif