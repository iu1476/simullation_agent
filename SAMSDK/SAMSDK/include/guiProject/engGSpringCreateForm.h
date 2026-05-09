#ifndef engGSpringCreateForm_h
#define engGSpringCreateForm_h


// File Name: engG_SpringCreateForm.h
// Description:

// Includes
// Begin local includes
#include <gfwCreateManagedForm.h>
#include <omuPrimTuple.h>

// Forward declarations
class SAMGuiObjectManager;
class gfwRepository;
class engGSpringCreateDB;

// Class definition
class engGSpringCreateForm : public gfwCreateManagedForm
{
	friend class engGSpringCreateDB;

	// Class Interface
	Q_OBJECT

protected:
	engGSpringCreateForm();

public:
	// Constructor and destructor:
	engGSpringCreateForm(SAMGuiObjectManager *owner, // initial dialog box data (not used)
		gfwRepository *); // repository state
	~engGSpringCreateForm();

	// Member Functions:
private:

	// Copy constructor and operators with no definitions:
	engGSpringCreateForm(const engGSpringCreateForm &);
	engGSpringCreateForm & operator=(const engGSpringCreateForm &);

	// Inherited virtual methods for mode management:
	void packageUserData(const char *);     // command string (not used)


protected:
	/// Returns the first dialog to be posted.
	virtual SAMDialog *getFirstDialog();
	virtual SAMDialog* getNextDialog(SAMDialog*);
};

#endif  // #ifdef engG_SpringCreateForm_h
