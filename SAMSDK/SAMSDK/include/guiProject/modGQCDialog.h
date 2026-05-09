/* -*- mode: c++ -*- */
#ifndef modGQCDialog_h
#define modGQCDialog_h

//
// Includes
//

// Begin local includes

#include <SQTGAPI.h>
#include <SAMDataDialog.h>

//
// Forward declarations
//
class SAMForm;
class modGQCForm;

//
// Class definition
//

class SQTGAPI modGQCDialog : public SAMDataDialog
{
    Q_OBJECT
protected:

    // Constructors:
    modGQCDialog(
        SAMForm* form,                  ///< Host form.
        const QString& title,          ///< Title string.
        uint actionButtonIds = 0,     ///< ID's of action buttons to be created.
        uint opts = DIALOG_NORMAL    ///< Options and hints.
    );

    modGQCDialog(
        SAMForm* form,                  ///< Host form.
        QWidget* owner,                ///< Owner widget.
        const QString& title,          ///< Title string.
        uint actionButtonIds = 0,     ///< ID's of action buttons to be created.
        uint opts = DIALOG_NORMAL
    );

public slots:

    void onCmdOk(int);
    void onCmdCancel(int);
    void onCmdApply(int);

public:
    // Destructor:
    ~modGQCDialog();

    // Interface for operations related to the data in the dialog

    virtual bool AreDataChanged() const;

    bool bailout();

    // The derived dialog should know if its values are valid.
    // This may include checking if there are values, checking domain validity
    // (positive, etc.) and checking rules of validity between values 
    // (x>y, etc.).
    // The implementation of the method will issue any needed error messages.
    virtual bool CheckValid();

    virtual int okBtnPressed();
    virtual int applyBtnPressed();
    virtual int cancelBtnPressed();
    virtual QString CommandString();

    void PopDown() { hide(); }

    modGQCForm* getQCForm() const { return qcForm; }

private:

    // Copy constructor and assignment operator with no definitions:
    modGQCDialog(const modGQCDialog&);
    modGQCDialog& operator=(const modGQCDialog&);

    // associated modGQCForm object. 0 if the associated
    // form is not a modGQCForm object.
    modGQCForm* qcForm; // 416, 52
};

#endif  // #ifdef modGQCDialog_h