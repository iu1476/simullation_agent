#ifndef prtGShellCylinderForm_h
#define prtGShellCylinderForm_h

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
class prtGShellCylinderForm : public SAMForm
{
	Q_OBJECT

	friend class prtGShellCylinderDB;
public:
	prtGShellCylinderForm(SAMGuiObjectManager* owner);

	~prtGShellCylinderForm();

private:
	/// Undefined copy constructor (this class has no copy semantics).
	prtGShellCylinderForm(const prtGShellCylinderForm&);

	/// Undefined assignment operator (this class has no copy semantics).
	prtGShellCylinderForm& operator=(const prtGShellCylinderForm&);

protected:
	SAMFloatKeyword			*sRadius;
	SAMFloatKeyword			*sLength;
	SAMFloatKeyword			*sAngle;

	SAMIntKeyword		*sAxialElementNum;
	SAMIntKeyword		*sCircularElementNum;
	SAMBoolKeyword		*bClosedCylinder;

	SAMStringKeyword		*descriptionKwd; // 256, 32
	SAMGuiCommand			*editCmd;

	virtual SAMDialog* getFirstDialog();
	gfwPartReposProxy* partsProxy;
};

#endif  // #ifdef prtGShellCylinderForm_h
