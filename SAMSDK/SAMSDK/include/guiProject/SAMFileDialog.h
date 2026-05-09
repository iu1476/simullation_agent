/* -*- mode: c++ -*- */
#ifndef SAMFileDialog_h
#define SAMFileDialog_h


// Includes

// Begin local includes
#include <SQTIAPI.h>
#include <SAMDataDialog.h>
#include <QFileDialog>

/*todo
#include <SAMTransition.h>
*/

// Forward declarations

class SAMGuiMode;
class QApplication;

/**
 *  This class is the base class for all data dialogs, which collect data from
 *  the user and typically collaborate with modes to process the data.
 */
class SQTIAPI SAMFileDialog : public SAMDialog
{
    Q_OBJECT
public:
    /// Constructor that creates a dialog box that occludes the main window.
    SAMFileDialog(
        const QString& title,      ///< Title string.
        uint opts = DIALOG_NORMAL   ///< Options and hints.
    );

    /// Constructor that creates a dialog box that occludes the main window.
    SAMFileDialog(
        SAMGuiMode* form,
        const QString& title,      ///< Title string.
        uint opts = DIALOG_NORMAL   ///< Options and hints.
    );

public:
    /// Destructor.
    virtual ~SAMFileDialog();

private:
    /// Undefined copy constructor (this class has no copy semantics).
    SAMFileDialog(const SAMFileDialog&);

    /// Undefined assignment operator (this class has no copy semantics).
    SAMFileDialog& operator=(const SAMFileDialog&);

Q_SIGNALS:
    void onFileSelected(const QString& val);

public slots:
    void onCmdOk();
    virtual void onCmdOk(int);

public:
    void setTargetAndMessage(QObject* target, QByteArray msg);

public:
    void setNameFilter(const QString&);
    void setNameFilters(const QStringList&);
    void selectNameFilter(const QString&);

    void setFileMode(QFileDialog::FileMode);

    void selectFile(const QString&);
    QStringList selectedFiles() const;

    void setAcceptMode(QFileDialog::AcceptMode);
    void setDirectory(const QString&);


public slots:
    // Message handler for performing tasks after the user presses the Cancel
    // button (or an action button that has the same semantics).
    void onCmdCancel();

    // Message handler for performing tasks after the user presses the OK
    // button (or an action button that has the same semantics).
    void onCmdSelectFile(const QString&);

    // Message handler for processing the state update of the dialog box.
    void onUpdState();

public:
    // Performs the standard bailout checks after the user presses the Cancel
    // button (or an action button with the same semantics); returns true if
    // no data of the dialog box were changed and the dialog box cancellation can
    // proceed.  This method is called by the onCmdCancel() message handler.
    // If the derived class defines its own message handler for the Cancel
    // button but still needs to perform the standard bailout checks, it
    // should call this method in the handler.
    // This method is also called by i_getModifiedDialogs used in CancelAllForms.
    bool bailout();

private:
    void createControlArea();

protected:

    /// Performs state processing during the GUI update cycles. This class
    /// provides an empty implementation of this method, and the derived
    /// class should redefine the method if it needs to process state updating.
    virtual void processUpdates();

    /// Sets the host mode after construction.
    void setMode(SAMGuiMode* mode) { guiMode = mode; }

    // Updates the activation state of the keywords that are used as targets
    // of the widgets of the dialog box.
    void updateKeywordActivationState();

public:
    virtual void show();

protected:

    // Data members
    QObjectList transitions;           ///< 376 State transitions.

private:
    SAMGuiMode* guiMode;            ///< 400, 50 Host mode.

    QFileDialog* fileDialog;
    QString defaultWorkingPath;

private:
    QObject* m_target;
    QByteArray m_message;
};


#endif  // #ifdef afxI_SAMFileDialog_h