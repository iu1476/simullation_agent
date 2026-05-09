#ifndef prtGShellSphereForm_h
#define prtGShellSphereForm_h

// Begin local includes
#include <SAMCreateEditForm.h>
// Forward declarations
class SAMGuiObjectManager;
class SAMGuiCommand;
class SAMFloatKeyword;
class SAMIntKeyword;
class gfwPartReposProxy;

// Class definition
class prtGShellSphereForm : public SAMForm
{
	Q_OBJECT
	friend class prtGShellSphereDB;
public:
	prtGShellSphereForm(SAMGuiObjectManager* owner);

	~prtGShellSphereForm();

private:
	/// Undefined copy constructor (this class has no copy semantics).
	prtGShellSphereForm(const prtGShellSphereForm&);

	/// Undefined assignment operator (this class has no copy semantics).
	prtGShellSphereForm& operator=(const prtGShellSphereForm&);

protected:
	virtual SAMDialog* getFirstDialog();

protected:
	SAMGuiCommand*		createCmd;
	SAMFloatKeyword*	sRadius;
	SAMIntKeyword*		elementSlice;

	gfwPartReposProxy *partsProxy;
};

#endif  // #ifdef prtGShellSphereForm_h