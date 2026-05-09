/* -*- mode: c++ -*- */
#ifndef kfdGPointCloudAFEditForm_h
#define kfdGPointCloudAFEditForm_h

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

class kfdGPointCloudAFEditForm : public gfwQCCreateStepForm
{
    friend class kfdGPointCloudAFDB;
    Q_OBJECT

public:
	kfdGPointCloudAFEditForm(SAMGuiObjectManager* owner, gfwRepository* repo);
	~kfdGPointCloudAFEditForm();

	virtual void Reset(const omuPrimTuple&);
	void packageUserData(const QString&);
private:
    // Copy constructor and operators with no definitions:
    kfdGPointCloudAFEditForm(const kfdGPointCloudAFEditForm&);
    kfdGPointCloudAFEditForm& operator=(const kfdGPointCloudAFEditForm&);

	kfdGPointCloudAFDB *editorDB;

public:
    // Inherited virtual methods for mode management:
    virtual SAMDialog* getFirstDialog();

};
#endif  