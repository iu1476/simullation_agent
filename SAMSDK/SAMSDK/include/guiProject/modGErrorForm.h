/* -*- mode: c++ -*- */
#ifndef modGErrorForm_h
#define modGErrorForm_h

// Begin local includes 
//
#include <SAMProcedureForm.h>

//
// Class definition
//

class modGErrorForm : public SAMProcedureForm
{
    Q_OBJECT

public:

    /// Constructor
    modGErrorForm(SAMGuiObjectManager* owner);

public slots:
    /// Message handler for resuming the form.
    void onCmdResume();

protected:

    /// Returns the error dialog.
    SAMDialog* getFirstDialog();

    /// Returns the message string that is to be shown in the dialog.
    QString getMessage() const;

    /// Returns true if the posted dialog should be modal.
    bool isModal() const;
};

#endif  // #ifdef modGErrorForm_h