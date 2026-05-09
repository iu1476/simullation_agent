#ifndef asmGRotateInstanceForm_h
#define asmGRotateInstanceForm_h

// Begin local includes
#include <SAMCreateEditForm.h>
// Forward declarations
class SAMGuiObjectManager;

// Class definition
class asmGRotateInstanceForm : public SAMForm
{
	Q_OBJECT
		friend class asmGRotateInstanceDB;
public:
	asmGRotateInstanceForm(SAMGuiObjectManager* owner);

	~asmGRotateInstanceForm();

private:
	/// Undefined copy constructor (this class has no copy semantics).
	asmGRotateInstanceForm(const asmGRotateInstanceForm&);

	/// Undefined assignment operator (this class has no copy semantics).
	asmGRotateInstanceForm& operator=(const asmGRotateInstanceForm&);

protected:
	virtual SAMDialog* getFirstDialog();
};

#endif  // #ifdef asmGCreateInstanceForm_h