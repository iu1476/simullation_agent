/* -*- mode: c++ -*- */
#ifndef gfwCreateDB_h
#define gfwCreateDB_h

// Includes

// Begin Local Includes
#include <SAMDataDialog.h>
#include <SQTGAPI.h>

class SAMForm;
class QString;
class QLineEdit;

/**
   This class is a generic create dialog.
 */
class SQTGAPI gfwCreateDB : public SAMDataDialog
{
    Q_OBJECT
public:

    /// Constructor.
    gfwCreateDB(
        SAMForm* form,                  ///< This dialog's form.
        const QString& title,          ///< Dialog title.
        QObject* nameTgt,
        uint opts = DIALOG_NORMAL | DIALOG_ACTIONS_SEPARATOR
    );

    /// Selects the input in the name text field.
    void selectName();

    QString ObjectName() const;

protected:

    QLineEdit* text; // 416, 52
};

#endif  // #ifdef gfwCreateDB_h