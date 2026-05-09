#ifndef prtGSolidCuboidForm_h
#define prtGSolidCuboidForm_h

// Begin local includes
#include <SAMCreateEditForm.h>
// Forward declarations
class SAMGuiObjectManager;
class SAMGuiCommand;
class SAMFloatKeyword;
class SAMIntKeyword;
class gfwPartReposProxy;

// Class definition
class prtGSolidCuboidForm : public SAMForm
{
	Q_OBJECT
	friend class prtGSolidCuboidDB;
public:
	prtGSolidCuboidForm(SAMGuiObjectManager* owner);

	~prtGSolidCuboidForm();

private:
	/// Undefined copy constructor (this class has no copy semantics).
	prtGSolidCuboidForm(const prtGSolidCuboidForm&);

	/// Undefined assignment operator (this class has no copy semantics).
	prtGSolidCuboidForm& operator=(const prtGSolidCuboidForm&);

protected:
	virtual SAMDialog* getFirstDialog();

protected:
	SAMGuiCommand*		createCmd;
	SAMFloatKeyword*	widthKw;
	SAMFloatKeyword*	lengthKw;
	SAMFloatKeyword*	heightKw;

	SAMFloatKeyword*		elementSizwKw;

	gfwPartReposProxy* partsProxy;
};

#endif  // #ifdef prtGSolidCuboidForm_h