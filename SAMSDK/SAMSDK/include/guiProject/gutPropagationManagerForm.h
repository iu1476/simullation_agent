/* -*- mode: c++ -*- */
#ifndef gutPropagationManagerForm_h
#define gutPropagationManagerForm_h

//
// Includes
//

// Begin local includes 

#include <SVAGMODGAPI.h>
#include <gfwManagerForm.h>
#include <SAMGuiObjectManager.h>

//
// Forward declarations
//

class SAMDialog;
class gutPropagationManagerDB;
class gutPropagationRepository;

//
// Class definition
//

class SVAGMODGAPI gutPropagationManagerForm : public gfwManagerForm
{
    Q_OBJECT

public:

    // Constructor and destructor:

    gutPropagationManagerForm(
        SAMGuiObjectManager* owner,
        gutPropagationRepository* repo,          ///< Object repository.
        const QString& title,         ///< Manager dialog title.
        const QString& prefix,        ///< Widget alias prefix for dialog.
        uint btnFlags = 0,           ///< Button placement flag.
        const gfwFunctionData* funcs = NULL, ///< Array with functions to show.
        const gfwColumnData* cols = NULL,       ///< Array with table column data.
        bool onlyAnalysisSteps = false);

    ~gutPropagationManagerForm();
	QString oncurrentSelected();

    gutPropagationManagerDB* ManagerDB()const 
    {
        return managerDB;
    }

protected:
    //Data members
    gutPropagationManagerDB* managerDB; // 264, 33
    bool onlyAnalysisSteps; // 272

protected:

    /// Returns the first dialog to be posted.
    virtual SAMDialog* getFirstDialog();

};

#endif  // #ifdef gutPropagationManagerForm_h