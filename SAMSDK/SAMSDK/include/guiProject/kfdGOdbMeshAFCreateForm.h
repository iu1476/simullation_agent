/* -*- mode: c++ -*- */
#ifndef kfdGOdbMeshAFCreateForm_h
#define kfdGOdbMeshAFCreateForm_h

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

class kfdGOdbMeshAFCreateForm : public gfwQCCreateStepForm
{
    Q_OBJECT

public:
    // Constructor and destructor:
    kfdGOdbMeshAFCreateForm(SAMGuiObjectManager* owner, gfwRepository* repo);
    ~kfdGOdbMeshAFCreateForm();

    // Virtual methods
    virtual void Reset(const omuPrimTuple&);

    void packageUserData(const QString&);
    // Interface to return values passed from the ker, removes the need
    // for the dialog to be a friend of the form.
    omuPrimTuple InitValues() const { return initValues; }

    virtual bool doCustomChecks();
private:
    // Copy constructor and operators with no definitions:
    kfdGOdbMeshAFCreateForm(const kfdGOdbMeshAFCreateForm&);
    kfdGOdbMeshAFCreateForm& operator=(const kfdGOdbMeshAFCreateForm&);

public:
    // Inherited virtual methods for mode management:
    virtual SAMDialog* getFirstDialog();

    kfdGOdbMeshAFDB* editorDB;
    omuPrimTuple initValues;
};
#endif  // #ifdef kfdGOdbMeshAFCreateForm_h