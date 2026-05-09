/* -*- mode: c++ -*- */
#ifndef prtGPartNewForm_h
#define prtGPartNewForm_h

//
// SECTION: Global includes
//

//
// Begin local includes 
//

#include <gfwQCCreateStepForm.h>

//
// Forward declarations
//
class prtGPartNewDB; 
//
// Class definition
//
class prtGPartNewForm : public gfwQCCreateStepForm
{
    Q_OBJECT
public:
    prtGPartNewForm(
        SAMGuiObjectManager *owner,
        gfwRepository* repo
        );
    ~prtGPartNewForm();

private:
    // Methods for mode initialization actions:
    // Copy constructor and operators with no definitions:
    prtGPartNewForm(const prtGPartNewForm&);
    prtGPartNewForm& operator=(const prtGPartNewForm&);

protected:
    /// Returns the first dialog to be posted.
    virtual SAMDialog *getFirstDialog();

private:
    prtGPartNewDB* db;
};
#endif  // #ifdef prtG_ImportAcisForm_h
