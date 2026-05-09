/* -*- mode: c++ -*- */
#ifndef gfwCreateForm_h
#define gfwCreateForm_h

// Includes

// Begin Local Includes
#include <SAMForm.h>
#include <SQTGAPI.h>

class gfwRepository;
class gfwCreateDB;
class SAMStringKeyword;

/**
   This class is the form for create dialog.
 */
class SQTGAPI gfwCreateForm : public SAMForm
{
    Q_OBJECT
public slots:

    int onCmdGetNext(int);
    int onCmdGetStringValue(QString&);

public:

    /// Constructor.
    gfwCreateForm(
        SAMGuiObjectManager* owner,     ///< Owner of this form.
        gfwRepository* repo,           ///< Object repository.
        const QString& title,          ///< Create dialog title.
        const QString& prefix          ///< Widget alias prefix for dialog.
    );

    /// Destructor.
    virtual ~gfwCreateForm();

protected:

    // Overridables

    /// Returns the create dialog.
    SAMDialog* getFirstDialog();

    /// Returns the editor dialog.
    SAMDialog* getNextDialog(SAMDialog*);

    /// Verifies the correctness of the target name.
    bool doCustomChecks();

    /// Returns the management function ID for editing the new item.
    virtual uint getEditFuncId() const;

    gfwRepository* repository; // 192, 24
    QString          dialogTitle; // 200, 25; 208, 26
    QString            aliasPrefix; // 216, 27; 224, 28

    SAMStringKeyword* nameTgt; // 232, 29
};

#endif  // #ifdef gfwCreateForm_h