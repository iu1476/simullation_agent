/* -*- mode: c++ -*- */
#ifndef SAMFileSelectorDialog_h
#define SAMFileSelectorDialog_h

// Begin local includes
#include <SQTIAPI.h>

#include <QFileDialog>


// Forward declarations
class SAMForm;
class SAMStringKeyword;
class SAMBoolKeyword;
class SAMStringTarget;
class SAMIntTarget;

/**
 *  This class extends the FXFileDialog class and is designed to work with
 *  the mode infrastructure.
 */
class SQTIAPI SAMFileSelectorDialog : public QFileDialog
{
    Q_OBJECT
protected:

    SAMForm *m_form;           ///< Form mode.

private:

    /// Undefined copy constructor (this class has no copy semantics).
    SAMFileSelectorDialog(const SAMFileSelectorDialog&);

    /// Undefined assignment operator (this class has no copy semantics).
    SAMFileSelectorDialog &operator=(const SAMFileSelectorDialog&);

public:

    /// Constructor typically used to create a dialog box that is posted by a
    /// mode (e.g. by getFirstDialog); a keyword is used for the pathName.  If
    /// the dialog box allows multiple selection, the pathName keyword contains
    /// comma-separated path names of all selected files.
    SAMFileSelectorDialog(SAMForm *form,           ///< Form.
                  const QString &title,         ///< Dialog box title.
              SAMStringKeyword *pathNameKw,        ///< Path name keyword.
              SAMBoolKeyword *readOnlyKw          ///< Read-only keyword.
    );

    /// Constructor typically used to create a dialog box that is posted from
    /// another dialog box (e.g. from a "Select..." button); a keyword is used
    /// for the pathName.  If the dialog box allows multiple selection, the
    /// pathName keyword contains comma-separated path names of all selected
    /// files.
    SAMFileSelectorDialog(QWidget *owner,         ///< Owner
                  const QString &title,         ///< Dialog box title.
              SAMStringKeyword *pathNameKw,        ///< Path name keyword.
              SAMBoolKeyword *readOnlyKw          ///< Read-only keyword.
    );

    /// Constructor typically used to create a dialog box that is posted by a
    /// mode (e.g. by getFirstDialog); a target is used for the pathName.  If
    /// the dialog box allows multiple selection, the pathName target contains
    /// comma-separated path names of all selected files.
    SAMFileSelectorDialog(SAMForm *form,             ///< Form.
                  const QString &title,           ///< Dialog box title.
                  SAMStringTarget *pathNameTgt,      ///< Path name target.
                  SAMBoolKeyword *readOnlyKw        ///< Read-only keyword.
                 );

    /// Constructor typically used to create a dialog box that is posted from
    /// another dialog box (e.g. from a "Select..." button); a target is used
    /// for the pathName.  If the dialog box allows multiple selection, the
    /// pathName target contains comma-separated path names of all selected
    /// files.
    SAMFileSelectorDialog(QWidget *owner,           ///< Owner
                  const QString &title,           ///< Dialog box title.
                  SAMStringTarget *pathNameTgt,      ///< Path name target.
                  SAMBoolKeyword *readOnlyKw        ///< Read-only keyword.
                 );

    int onCmdCancel();
    int onCmdOk();

    /// Destructor.
    virtual ~SAMFileSelectorDialog();
};
//***************************************************************************//

#endif // afxI_SAMFileSelectorDialog_h
