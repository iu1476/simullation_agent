#ifndef engGSpringEditorForm_h
#define engGSpringEditorForm_h

// Begin local includes
#include <gfwEditorForm.h>
#include <typTypeTag.h>

class engGSpringEditorForm : public gfwEditorForm
{
	Q_OBJECT

protected:
	engGSpringEditorForm();

public:
	engGSpringEditorForm(SAMGuiObjectManager *owner);
	~engGSpringEditorForm();

private:
	// Copy constructor and operators with no definitions:
	engGSpringEditorForm(const engGSpringEditorForm&);
	engGSpringEditorForm & operator=(const engGSpringEditorForm&);

	// Inherited virtual methods for mode management:
	int bailout();

	// Members:
	typTypeTag springType;
protected:
	/// Returns the first dialog to be posted.
	virtual SAMDialog *getFirstDialog();
};

#endif


