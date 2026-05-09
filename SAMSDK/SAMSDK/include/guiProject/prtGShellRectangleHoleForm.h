#ifndef prtGShellRectangleHoleForm_h
#define prtGShellRectangleHoleForm_h

// Begin local includes
#include <SAMCreateEditForm.h>
#include <SAMStringKeyword.h>

// Forward declarations
class SAMGuiObjectManager;
class SAMGuiCommand;
class SAMStringKeyword;
class SAMBoolKeyword;
class SAMFloatKeyword;
class SAMIntKeyword;
class SAMTogglableKeyword;
class SAMSymConstKeyword;
class gfwPartReposProxy;

// Class definition
class prtGShellRectangleHoleForm : public SAMForm
{
	Q_OBJECT

	friend class prtGShellRectangleHoleDB;
public:
	prtGShellRectangleHoleForm(SAMGuiObjectManager* owner);

	~prtGShellRectangleHoleForm();

private:
	/// Undefined copy constructor (this class has no copy semantics).
	prtGShellRectangleHoleForm(const prtGShellRectangleHoleForm&);

	/// Undefined assignment operator (this class has no copy semantics).
	prtGShellRectangleHoleForm& operator=(const prtGShellRectangleHoleForm&);

protected:
	SAMFloatKeyword			*sWidth;
	SAMFloatKeyword			*sLength;
	SAMFloatKeyword			*sRadius;

	SAMIntKeyword			*sXElementSize;
	SAMIntKeyword			*sYElementSize;
	SAMIntKeyword			*sCircleElementSize;
	SAMStringKeyword		*sEnableTriElement;

	SAMGuiCommand			*editCmd;

	gfwPartReposProxy *partsProxy;

	virtual SAMDialog* getFirstDialog();
};

#endif  // #ifdef prtGShellRectangleForm_h