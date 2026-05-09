#ifndef mgnGPartElementTypeForm_h
#define mgnGPartElementTypeForm_h

// Begin local includes
#include <SAMCreateEditForm.h>
// Forward declarations
class SAMGuiObjectManager;
class SAMGuiCommand;
class SAMBoolKeyword;
class gfwPartReposProxy;
class mgnGPartElementTypeDB;

// Class definition
class mgnGPartElementTypeForm : public SAMForm
{
	Q_OBJECT
		friend class mgnGPartElementTypeDB;
public:
	mgnGPartElementTypeForm(SAMGuiObjectManager* owner);

	~mgnGPartElementTypeForm();

private:
	/// Undefined copy constructor (this class has no copy semantics).
	mgnGPartElementTypeForm(const mgnGPartElementTypeForm&);

	/// Undefined assignment operator (this class has no copy semantics).
	mgnGPartElementTypeForm& operator=(const mgnGPartElementTypeForm&);

protected:
	virtual SAMDialog* getFirstDialog();

protected:
	mgnGPartElementTypeDB* PartElementTypeDB;
	SAMGuiCommand*		createCmd;
	SAMBoolKeyword *    isInclude;
	SAMBoolKeyword *    isReduced;
	SAMBoolKeyword *    stressCheckedId;
	SAMBoolKeyword *    standardCheckedId;
	SAMBoolKeyword *    isIncompatible;
	SAMBoolKeyword *    solidisReducedIntegr;

	gfwPartReposProxy *partsProxy;

};

#endif  