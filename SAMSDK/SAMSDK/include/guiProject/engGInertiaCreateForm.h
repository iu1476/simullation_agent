/* -*- mode: c++ -*- */

#ifndef engGInertiaCreateForm_h
#define engGInertiaCreateForm_h


// File Name: engG_InertiaCreateForm.h
//
// Description:
//
//

//
// Includes
//

// Begin local includes 

#include <gfwCreateManagedForm.h>
#include <omuPrimTuple.h>


//
// Forward declarations
//

class SAMGuiObjectManager;
class gfwRepository;
class engGInertiaCreateDB;


class engGInertiaCreateForm : public gfwCreateManagedForm
{

	// Friend class:
	friend class engGInertiaCreateDB;

	// Class Interface
	//
	Q_OBJECT

protected:
	engGInertiaCreateForm();

public:

	// Constructor and destructor:

	engGInertiaCreateForm(SAMGuiObjectManager *owner,
		// initial dialog box data (not used)
		gfwRepository *); // repository state
	~engGInertiaCreateForm();

	// Member Functions:
private:

	// Copy constructor and operators with no definitions:

	engGInertiaCreateForm(const engGInertiaCreateForm &);
	engGInertiaCreateForm & operator=(const engGInertiaCreateForm &);

	// Inherited virtual methods for mode management:

protected:

	/// Returns the first dialog to be posted.
	virtual SAMDialog *getFirstDialog();
	virtual SAMDialog* getNextDialog(SAMDialog*);
};


#endif  // #ifdef engG_InertiaCreateForm_h

