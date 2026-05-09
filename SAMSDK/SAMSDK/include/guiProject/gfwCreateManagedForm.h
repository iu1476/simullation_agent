/* -*- mode: c++ -*- */
#ifndef gfwCreateManagedForm_h
#define gfwCreateManagedForm_h

// Includes

// Begin Local Includes
#include <gfwCreateForm.h>

class gfwCreateDB;
class gfwEditorDB;

/**
   This class is the form for create dialog.
 */
class SQTGAPI gfwCreateManagedForm : public gfwCreateForm
{
    Q_OBJECT

public:

    /// Constructor.
    gfwCreateManagedForm( 
        SAMGuiObjectManager *owner,             ///< Owner of this form.
        gfwRepository *repo,                   ///< Object repository.
        const QString &title = QString(), ///< Create dialog title.
	    const QString &prefix = ""             ///< Widget alias prefix for dialog.
    );
    
    /// Destructor.
    virtual ~gfwCreateManagedForm();

protected:
    // Overridables

    /// Returns the create dialog, defaults to a simple gfwCreateDB.
    SAMDialog* getFirstDialog();

    /// Verifies the correctness of the target name or checks validity
    /// of the editor dialog contents, depending on the context.
    bool doCustomChecks();

    /// Retrieves the command string from the editor dialog.
    QString getCommandString();

    // Members
    gfwCreateDB  *createDB;   // 240, 30 ///< The Create dialog.
    gfwEditorDB  *editorDB;   // 248, 31 /< The Editor dialog.
};

#endif  // #ifdef gfwCreateManagedForm_h
