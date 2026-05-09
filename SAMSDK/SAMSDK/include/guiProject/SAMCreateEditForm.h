/* -*- mode: c++ -*- */
#ifndef SAMCreateEditForm_h
#define SAMCreateEditForm_h


// Begin local includes

#include <SQTIAPI.h>
#include <SAMForm.h>
#include <SAMSequenceString.h>

/**
 *  This class is the base class for the forms that create and
 *  edit objects.
 */

class SQTIAPI SAMCreateEditForm : public SAMForm
{
    Q_OBJECT

public slots:
    int onCmdActivate(QObject*, uint, void*);

public:

    /// Flags for setting the operating mode.
    enum Mode 
    {
        CREATE,         ///< Configure form to create new items.
        EDIT            ///< Configure form to edit existing items.
    };

    /// Constructor.

    ///< Owner (a module or a toolset) of the form.
    ///< Execution mode.
    SAMCreateEditForm(SAMGuiObjectManager *owner, Mode mode);

    /// Returns the execution mode.
    Mode getExecutionMode() const;

protected:

    /// Returns the number of invocation arguments.
    int getNumArguments() const;

    /// Returns one invocation argument.
    QString getArgument(int index) const;

    /// Returns a comma-separated string with all invocation arguments.
    QString getArguments() const;
private:
    SAMSequenceString arguments;   // 192 Invocation arguments.
    Mode execMode;                 // 232, 58 Execution mode.
};


#endif  // #ifdef SAMCreateEditForm_h
