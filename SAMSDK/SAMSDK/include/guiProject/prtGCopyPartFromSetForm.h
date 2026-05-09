/* -*- mode: c++ -*- */

#ifndef prtGCopyPartFromSetForm_h
#define prtGCopyPartFromSetForm_h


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
class prtGCopyPartFromSetDB;


class prtGCopyPartFromSetForm : public SAMForm
{

	// Friend class:
	friend class prtGCopyPartFromSetDB;

	// Class Interface
	//
	Q_OBJECT

protected:
	prtGCopyPartFromSetForm();

public:

	// Constructor and destructor:

	prtGCopyPartFromSetForm(SAMGuiObjectManager *owner); // repository state
	~prtGCopyPartFromSetForm();

	// Member Functions:
private:

	// Copy constructor and operators with no definitions:

	prtGCopyPartFromSetForm(const prtGCopyPartFromSetForm &);
	prtGCopyPartFromSetForm & operator=(const prtGCopyPartFromSetForm &);

	// Inherited virtual methods for mode management:

protected:

	/// Returns the first dialog to be posted.
	virtual SAMDialog *getFirstDialog();
};


#endif  // #ifdef engG_InertiaCreateForm_h

