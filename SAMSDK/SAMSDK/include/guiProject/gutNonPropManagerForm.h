/* -*- mode: c++ -*- */
#ifndef gutNonPropManagerForm_h
#define gutNonPropManagerForm_h

// Includes

// Begin Local Includes
#include <SVAGMODGAPI.h>
#include <gfwManagerForm.h>        /// gfwFunctionData and gfwColumnData defs

class gutNonPropManagerDB;
class gfwFunctionData;
class gutNonPropRepository;

/**
   This class is a form for manager dialogs.
 */
class SVAGMODGAPI gutNonPropManagerForm : public gfwManagerForm
{
    Q_OBJECT

public:
    /// Constructor.
    gutNonPropManagerForm( 
        SAMGuiObjectManager*owner,
        gutNonPropRepository *repo,           ///< Object repository.
        const QString &title,        ///< Manager dialog title.
        const QString &prefix,         ///< Widget alias prefix for dialog.
        int btnFlags = 0,            ///< Button placement flag.
        const gfwFunctionData *funcs = NULL,   ///< Array with functions to show.
        const gfwColumnData *cols = NULL,      ///< Array with table column data.
	int pCriteria = -1            // By default, padding is disabled
    );
    
    /// Destructor.
    ~gutNonPropManagerForm();

    /// Returns the manager dialog.
    SAMDialog * getFirstDialog();

    gutNonPropManagerDB *dialog;
    int padCriteria;
};


#endif  // #ifdef gutNonPropManagerForm_h
