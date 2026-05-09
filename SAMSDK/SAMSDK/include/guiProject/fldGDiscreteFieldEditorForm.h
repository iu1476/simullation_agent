/* -*- mode: c++ -*- */
#ifndef fldGDiscreteFieldEditorForm_h
#define fldGDiscreteFieldEditorForm_h

// Begin local includes

#include <gfwEditorForm.h>

class SAMGuiObjectManager;
class KfdGDiscreteFieldRepository;
class fldGDiscreteFieldEditorDB;


class fldGDiscreteFieldEditorForm : public gfwEditorForm
{
	Q_OBJECT
private:
	friend class fldGDiscreteFieldEditorDB;

protected:
	fldGDiscreteFieldEditorForm();

	//KfdGDiscreteFieldRepository* modelRepo;


public:

	// Constructor and destructor:

	//CREATE
	fldGDiscreteFieldEditorForm(
		SAMGuiObjectManager *owner,  
		KfdGDiscreteFieldRepository *repo
	);
	//EDIT
	fldGDiscreteFieldEditorForm(
		SAMGuiObjectManager *owner  
	);
	~fldGDiscreteFieldEditorForm();

	SAMDialog* getFirstDialog();
	virtual bool doCustomChecks();

private:

	fldGDiscreteFieldEditorDB *editDB;
};


#endif 
