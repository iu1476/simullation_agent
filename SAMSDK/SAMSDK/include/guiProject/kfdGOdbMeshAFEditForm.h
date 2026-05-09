/* -*- mode: c++ -*- */
#ifndef kfdGOdbMeshAFEditForm_h
#define kfdGOdbMeshAFEditForm_h

//
// Includes
//

// Begin local includes
#include <gfwQCCreateStepForm.h>

//
// Forward declarations
//

class SAMGuiObjectManager;
class gfwRepository;
class kfdGOdbMeshAFDB;

//
// Class definition
//

class kfdGOdbMeshAFEditForm : public gfwQCCreateStepForm
{
    Q_OBJECT

public:
    // Constructor and destructor:
    kfdGOdbMeshAFEditForm(SAMGuiObjectManager* owner, gfwRepository* repo);
    ~kfdGOdbMeshAFEditForm();

    // Virtual methods
    virtual void Reset(const omuPrimTuple&);

    void packageUserData(const QString&);
    // Interface to return values passed from the ker, removes the need
    // for the dialog to be a friend of the form.
    omuPrimTuple InitValues() const { return initValues; }

    virtual bool doCustomChecks();
private:
    // Copy constructor and operators with no definitions:
    kfdGOdbMeshAFEditForm(const kfdGOdbMeshAFEditForm&);
    kfdGOdbMeshAFEditForm& operator=(const kfdGOdbMeshAFEditForm&);

public:
    // Inherited virtual methods for mode management:
    virtual SAMDialog* getFirstDialog();

    kfdGOdbMeshAFDB* editorDB;
    omuPrimTuple initValues;
};
#endif  // #ifdef kfdGOdbMeshAFCreateForm_h