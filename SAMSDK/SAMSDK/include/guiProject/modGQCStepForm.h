/* -*- mode: c++ -*- */
#ifndef modGQCStepForm_h
#define modGQCStepForm_h

//
// Forward declarations
class modGQCStepForm;

//

//
// Begin local includes 
//
#include <SQTGAPI.h>
#include <SAMProcedureForm.h>
class omuPrimTuple;

//
// Class definition
//

class SQTGAPI modGQCStepForm : public SAMProcedureForm
{
    Q_OBJECT
public:

    ///< Owner (a module or a toolset) of the form.
    modGQCStepForm(SAMGuiObjectManager* owner);

    virtual ~modGQCStepForm();

    virtual void Reset(const omuPrimTuple&) = 0;

    /// Message handler for cancelling the form.
    int onCmdCancel(int);

    /// Message handler for performing necessary actions after the user commits
    /// the data of the current dialog (typically by pressing the OK or the
    /// Apply button).  The handler returns 1 if no errors are detected.
    int onCmdCommit(int);

    virtual void packageUserDataForApply(const QString&);

private:
    //  Copy constructor and operators not provided
    modGQCStepForm(const modGQCStepForm&);
    modGQCStepForm& operator=(const modGQCStepForm&);
    int operator == (const modGQCStepForm&)const;
    int operator != (const modGQCStepForm&)const;
};

#endif  // #ifdef modGQCStepForm_h
