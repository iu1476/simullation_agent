/* -*- mode: c++ -*- */
#ifndef rgnGRegionCreateForm_h
#define rgnGRegionCreateForm_h

// Begin local includes
#include <mmgGRemoteModeInstaller.h>
#include <gfwQCCreateStepForm.h>

// Forward declarations
class SAMDialog;
class gfwRepository;
class rgnGSetCreateDB;

//
// Class definition
//

class rgnGRegionCreateForm : public gfwQCCreateStepForm

{
    Q_OBJECT
public:

    // Constructor and destructor:
    rgnGRegionCreateForm(SAMGuiObjectManager* owner, gfwRepository* repo);
    ~rgnGRegionCreateForm();

    virtual void packageUserData(const QString& cmd);
    void Reset(const omuPrimTuple&);

protected:

    // Copy constructor and operators with no definitions:
    rgnGRegionCreateForm(const rgnGRegionCreateForm&);
    rgnGRegionCreateForm& operator=(const rgnGRegionCreateForm&);

    /// Returns the first dialog to be posted.
    virtual SAMDialog* getFirstDialog();

    rgnGSetCreateDB* createDB; // 624, 78
    omuPrimTuple initValues;  // 632 dialog box initial data
};

#endif  // #ifdef rgnGRegionCreateForm_h