#ifndef mgnGMeshRebulidForm_h
#define mgnGMeshRebulidForm_h

// Begin local includes
#include <SAMCreateEditForm.h>
// Forward declarations
class SAMGuiObjectManager;
class SAMGuiCommand;
class SAMStringKeyword;
class SAMFloatKeyword;

// Class definition
class mgnGMeshRebulidForm : public SAMForm
{
	Q_OBJECT
		friend class mgnGMeshRebulidDB;
public:
	mgnGMeshRebulidForm(SAMGuiObjectManager* owner);

	~mgnGMeshRebulidForm();

private:
	/// Undefined copy constructor (this class has no copy semantics).
	mgnGMeshRebulidForm(const mgnGMeshRebulidForm&);

	/// Undefined assignment operator (this class has no copy semantics).
	mgnGMeshRebulidForm& operator=(const mgnGMeshRebulidForm&);

protected:
	virtual SAMDialog* getFirstDialog();

protected:
	SAMGuiCommand*		createCmd;
	SAMStringKeyword*   regionNameKW;
	SAMFloatKeyword*	meshSizeKw;
	//SAMStringKeyword*   modelNameKW;
	//SAMStringKeyword*   partNameKW;
};

#endif  // #ifdef prtGShellRectangleForm_h