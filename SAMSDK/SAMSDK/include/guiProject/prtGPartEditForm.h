#ifndef prtGPartEditForm_h
#define prtGPartEditForm_h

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
class ubiModelRepository;
class prtGPartRepository;

// Class definition
class prtGPartEditForm : public SAMCreateEditForm
{
	Q_OBJECT

	friend class prtGPartEditDB;
public:
	prtGPartEditForm(SAMGuiObjectManager* owner, prtGPartRepository* repo, Mode mode);

	~prtGPartEditForm();

private:
	/// Undefined copy constructor (this class has no copy semantics).
	prtGPartEditForm(const prtGPartEditForm&);

	/// Undefined assignment operator (this class has no copy semantics).
	prtGPartEditForm& operator=(const prtGPartEditForm&);

protected:
	SAMStringKeyword		*nameKwd;
	SAMStringKeyword		*descriptionKwd; // 256, 32
	SAMGuiCommand			*editCmd;
	prtGPartRepository		*partRepository;

	virtual SAMDialog* getFirstDialog();
};

#endif  // #ifdef ptrEditForm_h