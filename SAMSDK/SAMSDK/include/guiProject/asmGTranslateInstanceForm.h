#ifndef asmGTranslateInstanceForm_h
#define asmGTranslateInstanceForm_h

// Begin local includes
#include <SAMCreateEditForm.h>
// Forward declarations
class SAMGuiObjectManager;

// Class definition
class asmGTranslateInstanceForm : public SAMForm
{
	Q_OBJECT
		friend class asmGTranslateInstanceDB;
public:
	asmGTranslateInstanceForm(SAMGuiObjectManager* owner);

	~asmGTranslateInstanceForm();

private:
	/// Undefined copy constructor (this class has no copy semantics).
	asmGTranslateInstanceForm(const asmGTranslateInstanceForm&);

	/// Undefined assignment operator (this class has no copy semantics).
	asmGTranslateInstanceForm& operator=(const asmGTranslateInstanceForm&);

protected:
	virtual SAMDialog* getFirstDialog();

};

#endif  // #ifdef asmGCreateInstanceForm_h