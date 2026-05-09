/* -*- mode: c++ -*- */
#ifndef kfdGPointCloudAFCreateForm_h
#define kfdGPointCloudAFCreateForm_h

//
// Includes
//

// Begin local includes
//#include <gfwCreateManagedForm.h>
#include <gfwQCCreateStepForm.h>
//
// Forward declarations
//

class SAMGuiObjectManager;
class gfwEditorDB;
class gfwRepository;
class kfdGAnalyticalFieldCreateDB;
class kfdGPointCloudAFDB;

//
// Class definition
//

class kfdGPointCloudAFCreateForm : public gfwQCCreateStepForm
{
    friend class kfdGPointCloudAFDB;
    Q_OBJECT

public:
	kfdGPointCloudAFCreateForm(SAMGuiObjectManager* owner, gfwRepository* repo);
	~kfdGPointCloudAFCreateForm();

	void packageUserData(const QString&);
private:
    // Copy constructor and operators with no definitions:
    kfdGPointCloudAFCreateForm(const kfdGPointCloudAFCreateForm&);
    kfdGPointCloudAFCreateForm& operator=(const kfdGPointCloudAFCreateForm&);

	kfdGPointCloudAFDB *editorDB;

public:
    // Inherited virtual methods for mode management:
    virtual SAMDialog* getFirstDialog();

};
#endif  // #ifdef kfdGPointCloudAFCreateForm_h