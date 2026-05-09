#ifndef engGInertiaEditorForm_h
#define engGInertiaEditorForm_h

// Begin local includes


#include <gfwEditorForm.h>
#include <typTypeTag.h>

class engGInertiaEditorForm : public gfwEditorForm
{

	Q_OBJECT

protected:
	engGInertiaEditorForm();

public:

	engGInertiaEditorForm(SAMGuiObjectManager *owner);
	~engGInertiaEditorForm();

private:

	// Copy constructor and operators with no definitions:

	engGInertiaEditorForm(const engGInertiaEditorForm&);
	engGInertiaEditorForm & operator=(const engGInertiaEditorForm&);

	// Inherited virtual methods for mode management:


	int bailout();
	typTypeTag inertiaType;
protected:

	/// Returns the first dialog to be posted.
	virtual SAMDialog *getFirstDialog();
};



#endif 


