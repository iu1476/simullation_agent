#ifndef asmGCreateInstanceForm_h
#define asmGCreateInstanceForm_h

// Begin local includes
#include <SAMCreateEditForm.h>
// Forward declarations
class SAMGuiObjectManager;
class SAMGuiCommand;
class SAMStringKeyword;

// Class definition
class asmGCreateInstanceForm : public SAMForm
{
	Q_OBJECT
	friend class asmGCreateInstanceDB;
public:
	asmGCreateInstanceForm(SAMGuiObjectManager* owner);

	~asmGCreateInstanceForm();

private:
	/// Undefined copy constructor (this class has no copy semantics).
	asmGCreateInstanceForm(const asmGCreateInstanceForm&);

	/// Undefined assignment operator (this class has no copy semantics).
	asmGCreateInstanceForm& operator=(const asmGCreateInstanceForm&);

protected:
	virtual SAMDialog* getFirstDialog();

protected:
	SAMGuiCommand*		partCmd;
	SAMGuiCommand*		createCmd;
	SAMStringKeyword*	instanceNmaeKw;
	SAMStringKeyword*	partKw;

};

#endif  // #ifdef asmGCreateInstanceForm_h