/* -*- mode: c++ -*- */
#ifndef prtGPartManagerForm_h
#define prtGPartManagerForm_h
///////////////////////////////////////////////////////////////////////////////
//
// File Name: prtGPartManagerForm.h
//
// Description:
//
//    This file contains the definition of the prtGPartManagerForm class.
//    This class is derived from the modGQCForm class.
//

//
// Includes
//

// Begin local includes 

#include <gfwManagerForm.h>
#include <qtablewidget.h>

//
// Forward declarations
//
class QString;
class gfwRepository;
class modGQCDialog;
class mmgGModeInstaller;
class modGFormContinuationCB;
class objObjectPtr;


//
// Class definition
//

class prtGPartManagerForm : public gfwManagerForm
{
	Q_OBJECT

protected:
	prtGPartManagerForm();

public:
	// Constructor and destructor:
	prtGPartManagerForm(SAMGuiObjectManager* owner,
		gfwRepository* repo,        ///< Object repository.
		const QString& title,     ///< Manager dialog title.
		const QString& prefix,      ///< Widget alias prefix for dialog.
		uint btnFlags = 0,         ///< Button placement flag.
		const gfwFunctionData* funcs = NULL,   ///< Array with functions to show.
		const gfwColumnData* cols = NULL       ///< Array with table column data.
	);
	~prtGPartManagerForm();

	QString oncurrentSelected();
	int getTableRowCount() const;
	int getCurrentRowIndex() const;

private:

protected:

	/// Returns the first dialog to be posted.
	virtual SAMDialog* getFirstDialog();
};

#endif  // #ifdef prtGPartManagerFormh