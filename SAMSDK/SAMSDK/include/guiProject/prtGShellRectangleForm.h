#ifndef prtGShellRectangleForm_h
#define prtGShellRectangleForm_h

// Begin local includes
#include <SAMCreateEditForm.h>
// Forward declarations
class SAMGuiObjectManager;
class SAMGuiCommand;
class SAMFloatKeyword;
class SAMIntKeyword;
class gfwPartReposProxy;

// Class definition
class prtGShellRectangleForm : public SAMForm
{
	Q_OBJECT
	friend class prtGShellRectangleDB;
public:
	prtGShellRectangleForm(SAMGuiObjectManager* owner);

	~prtGShellRectangleForm();

private:
	/// Undefined copy constructor (this class has no copy semantics).
	prtGShellRectangleForm(const prtGShellRectangleForm&);

	/// Undefined assignment operator (this class has no copy semantics).
	prtGShellRectangleForm& operator=(const prtGShellRectangleForm&);

protected:
	virtual SAMDialog* getFirstDialog();

protected:
	SAMGuiCommand*		createCmd;
	SAMFloatKeyword*	widthKw;
	SAMFloatKeyword*	lengthKw;
	SAMIntKeyword*		elementNumberAlongYKw;
	SAMIntKeyword*		elementNumberAlongXKw;
	gfwPartReposProxy* partsProxy;
};

#endif  // #ifdef prtGShellRectangleForm_h