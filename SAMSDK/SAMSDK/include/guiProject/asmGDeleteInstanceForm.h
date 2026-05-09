#ifndef asmGDeleteInstanceForm_h
#define asmGDeleteInstanceForm_h

// Begin local includes
#include <SAMCreateEditForm.h>
// Forward declarations
class SAMGuiObjectManager;
class SAMGuiCommand;
class SAMStringKeyword;

// Class definition
class asmGDeleteInstanceForm : public SAMForm
{
	Q_OBJECT
	friend class asmGDeleteInstanceDB;
public:
	asmGDeleteInstanceForm(SAMGuiObjectManager* owner);

	~asmGDeleteInstanceForm();

private:
	/// Undefined copy constructor (this class has no copy semantics).
	asmGDeleteInstanceForm(const asmGDeleteInstanceForm&);

	/// Undefined assignment operator (this class has no copy semantics).
	asmGDeleteInstanceForm& operator=(const asmGDeleteInstanceForm&);

protected:
	virtual SAMDialog* getFirstDialog();

protected:
	SAMGuiCommand*		deleteCmd;
	SAMStringKeyword*	nameKw;

};

#endif  // #ifdef asmGDeleteInstanceForm_h