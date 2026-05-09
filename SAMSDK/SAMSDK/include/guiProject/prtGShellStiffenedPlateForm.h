#ifndef prtGShellStiffenedPlateForm_h
#define prtGShellStiffenedPlateForm_h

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
class prtGShellStiffenedPlateForm : public SAMForm
{
	Q_OBJECT

	friend class prtGShellStiffenedPlateDB;
public:
	prtGShellStiffenedPlateForm(SAMGuiObjectManager* owner);

	~prtGShellStiffenedPlateForm();

private:
	/// Undefined copy constructor (this class has no copy semantics).
	prtGShellStiffenedPlateForm(const prtGShellStiffenedPlateForm&);

	/// Undefined assignment operator (this class has no copy semantics).
	prtGShellStiffenedPlateForm& operator=(const prtGShellStiffenedPlateForm&);


protected:
	SAMGuiCommand			*stiffenedPlateCmd;

	SAMStringKeyword		*tabelXKw;
	SAMStringKeyword		*tabelYKw;

	SAMStringKeyword		*insertPtKw;
	SAMStringKeyword		*startVectorKw;
	SAMStringKeyword		*endVectorPtKw;
	SAMFloatKeyword			*angleKw;

	SAMIntKeyword			* includePlateKW;
	SAMIntKeyword			* addBeamsOnTheSidesKW;

	SAMIntKeyword			* tableXNum;
	SAMIntKeyword			* tableYNum;

	SAMStringKeyword		*modelNameKw;
	SAMStringKeyword		*partNameKw;

	SAMFloatKeyword			*thicknessKw;
	SAMStringKeyword*		beamXOrientationKw;
	SAMStringKeyword*		beamYOrientationKw;

	SAMStringKeyword*		profileXKw;
	SAMStringKeyword*		profileYKw;

	SAMStringKeyword*		materialYKw;

	gfwPartReposProxy* partsProxy;

	virtual SAMDialog* getFirstDialog();
};

#endif  // #ifdef prtGShellStiffenedPlateForm_h
