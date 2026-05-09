/* -*- mode: c++ -*- */
#ifndef prtGPartCreateForm_h
#define prtGPartCreateForm_h

//
// Begin local includes
//
#include <gfwQCCreateStepForm.h>

//
// Forward declarations
//
class QDialog;
class gfwRepository;
class prtGPartCreateDB;

//
// Class definition
//
class prtGPartCreateForm : public gfwQCCreateStepForm
{
    Q_OBJECT
    friend class prtGPartCreateDB;
public:
    // Constructors and destructor
    prtGPartCreateForm(SAMGuiObjectManager* owner, gfwRepository* repo);      // Repository
    ~prtGPartCreateForm();

    virtual void packageUserData(const QString& cmd);

    //  Method for the reset of the dialog box with values passed from
    // the ker
    void Reset(const omuPrimTuple&);

private:

    // Copy constructor and operators with no definitions:
    prtGPartCreateForm(const prtGPartCreateForm&);
    prtGPartCreateForm& operator=(const prtGPartCreateForm&);

    // Method for creating the associated dialog box:
protected:

    /// Returns the first dialog to be posted.
    virtual SAMDialog* getFirstDialog();

    /// Verifies the correctness of the target name.
    bool doCustomChecks();
};
#endif  // #ifdef prtG_PartCreateForm_h