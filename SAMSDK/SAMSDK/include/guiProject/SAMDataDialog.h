/* -*- mode: c++ -*- */
#ifndef SAMDataDialog_h
#define SAMDataDialog_h


// Includes

// Begin local includes
#include <SQTIAPI.h>
#include <SAMDialog.h>

/*todo
#include <SAMTransition.h>
*/

// Forward declarations

class SAMBoolKeyword;
class SAMTogglableKeyword;
class SAMFloatKeyword;
class SAMGuiMode;
class SAMIntKeyword;
class SAMFloatTarget;
class SAMIntTarget;
class SAMTupleKeyword;
class SAMKeyword;
class SAMKeywordException;
class SAMTextField;
class QApplication;


/// Flags for data dialog box options.
enum
{
    DATADIALOG_BAILOUT = 0x20000000     ///< Perform bailout checks when the Cancel button is clicked.
};


/**
 *  This class is the base class for all data dialogs, which collect data from
 *  the user and typically collaborate with modes to process the data.
 */
class SQTIAPI SAMDataDialog : public SAMDialog
{
    Q_OBJECT
public:

    /// Destructor.
    virtual ~SAMDataDialog();

protected:
    /// Constructor that creates a dialog box that occludes the main window.
    SAMDataDialog(
        SAMGuiMode* mode,               ///< Host mode.
        const QString& title,      ///< Title string.
        uint actionButtonIds,     ///< ID's of action buttons to be created.
        uint opts = DIALOG_NORMAL   ///< Options and hints.
    );

    /// Constructor that creates a dialog box that occludes its owner widget.
    SAMDataDialog(
        SAMGuiMode* mode,                  ///< Host mode.
        QWidget* owner,                ///< Owner widget.
        const QString& title,          ///< Title string.
        uint actionButtonIds,          ///< ID's of action buttons to be created.
        uint opts = DIALOG_NORMAL      ///< Options and hints.
    );

private:

    /// Undefined copy constructor (this class has no copy semantics).
    SAMDataDialog(const SAMDataDialog&);

    /// Undefined assignment operator (this class has no copy semantics).
    SAMDataDialog& operator=(const SAMDataDialog&);

public:
    /// Handles the error that occurs when the given keyword or target contains
    /// invalid contents.  This method will select the contents of the widget
    /// that is set for the keyword or target (with setWidgetForKeyword()).  If
    /// no such widget is specified explicitly, it will select the contents of
    /// the widget that has the keyword or target as its message target.
    void onKeywordError(
        const QObject* kwd     ///< Object that contains invalid contents.
    );

    /// Handles the error that occurs when the given tuple keyword or target
    /// contains an invalid element.  This method will select the contents of
    /// the widget that is set for the element of the keyword or target (with
    /// setWidgetForKeyword()).  If no such widget is specified explicitly, it
    /// will select the contents of the widget that has the keyword or target
    /// as its message target.
    void onTupleError(
        const QObject* tupleKwd, ///< Object that contains invalid element.
        int index               ///< Element index.
    );

    /// Handles the error that occurs when the given table keyword or target
    /// contains an invalid element.  This method will select the contents of
    /// the widget that is set for the element of the keyword or target (with
    /// setWidgetForKeyword()).  If no such widget is specified explicitly, it
    /// will select the contents of the widget that has the keyword or target
    /// as its message target.
    void onTableError(
        const QObject* tableKwd, ///< Object that contains invalid element.
        int row,                ///< Row index.
        int col                 ///< Column index.
    );

    /// Returns the dialog box's host mode.
    SAMGuiMode* getMode() const { return guiMode; }

    // Methods used for creating associations between widgets and
    // keywords that are edited by them.

    /// Returns true if the target is used by one of the widgets in the dialog box.
    virtual bool isTargetUsed(const QObject* tgt);

    /// Returns the user-specified editor for the the keyword.
    QWidget* getWidgetForKeyword(
        const QObject* kwd,    ///< The edited keyword.
        int i = -1,           ///< Optional element index, or row index.
        int j = -1            ///< Optional column index.
    );

    /// Sets the widget as an editor of the given keyword.
    void setWidgetForKeyword(
        QWidget* widget,       ///< The editor widget.
        const QObject* kwd,    ///< The edited keyword.
        int i = -1,           ///< Optional element index, or row index
        int j = -1            ///< Optional column index.
    );

    /* todo
    // Methods used for managing transitions

    /// Adds a finite state transition to the dialog box. When the expression
    /// "keyword.getValue() op value" evaluates to true, an sel message will be
    /// sent to the tgt object.
    void addTransition(
        const SAMBoolKeyword* keyword,  ///< Keyword.
        SAMTransition::Operator op,     ///< Operator type.
        bool value,                   ///< Reference value.
        QObject* tgt,                  ///< Message target.
        FXSelector sel,                 ///< Message selector.
        void* ptr = 0                   ///< Message data.
    );

    /// Adds a finite state transition to the dialog box. When the expression
    /// "keyword.getValue() op value" evaluates to true, an sel message will be
    /// sent to the tgt object.
    void addTransition(
        const SAMFloatKeyword* keyword, ///< Keyword.
        SAMTransition::Operator op,     ///< Operator type.
        FXdouble value,                 ///< Reference value.
        QObject* tgt,                  ///< Message target.
        FXSelector sel,                 ///< Message selector.
        void* ptr = 0                   ///< Message data.
    );

    /// Adds a finite state transition to the dialog box. When the expression
    /// "keyword.getValue() op value" evaluates to true, an sel message will be
    /// sent to the tgt object.
    void addTransition(
        const SAMIntKeyword* keyword,   ///< Keyword.
        SAMTransition::Operator op,     ///< Operator type.
        int value,                    ///< Reference value.
        QObject* tgt,                  ///< Message target.
        FXSelector sel,                 ///< Message selector.
        void* ptr = 0                   ///< Message data.
    );

    /// Adds a finite state transition to the dialog box. When the expression
    /// "keyword.getValue() op value" evaluates to true, an sel message will be
    /// sent to the tgt object.
    void addTransition(
        const SAMTogglableKeyword* keyword,   ///< Keyword.
        SAMTransition::Operator op,     ///< Operator type.
        int value,                    ///< Reference value.
        QObject* tgt,                  ///< Message target.
        FXSelector sel,                 ///< Message selector.
        void* ptr = 0                   ///< Message data.
    );

    /// Adds a finite state transition to the dialog box. When the expression
    /// "target.getValue() op value" evaluates to true, an sel message will be
    /// sent to the tgt object.
    void addTransition(
        const SAMFloatTarget* target,   ///< Target.
        SAMTransition::Operator op,     ///< Operator type.
        FXdouble value,                 ///< Reference value.
        QObject* tgt,                  ///< Message target.
        FXSelector sel,                 ///< Message selector.
        void* ptr = 0                   ///< Message data.
    );

    /// Adds a finite state transition to the dialog box. When the expression
    /// "target.getValue() op value" evaluates to true, an sel message will be
    /// sent to the tgt object.
    void addTransition(
        const SAMIntTarget* target,     ///< Target.
        SAMTransition::Operator op,     ///< Operator type.
        int value,                    ///< Reference value.
        QObject* tgt,                  ///< Message target.
        FXSelector sel,                 ///< Message selector.
        void* ptr = 0                   ///< Message data.
    );*/

public slots:
    // Message handler for standard actions in button group
    virtual void onActionButtonClicked(int);
    // Message handler for performing tasks after the user presses the Apply
    // button (or an action button that has the same semantics).
    virtual void onCmdApply(int);

    // Message handler for performing tasks after the user presses the Cancel
    // button (or an action button that has the same semantics).
    virtual void onCmdCancel(int);

    // Message handler for performing tasks after the user presses the
    // Continue button.
    virtual void onCmdContinue(int);
    // Message handler for populating the dialog box widgets with their default
    // values after the user presses the Defaults action button.
    void onCmdDefaults();

    // Message handler for performing tasks after the user presses the OK
    // button (or an action button that has the same semantics).
    virtual void onCmdOk(int);

    // Message handler for processing the state update of the dialog box.
    void onUpdState();

    // Performs the standard bailout checks after the user presses the Cancel
    // button (or an action button with the same semantics); returns true if
    // no data of the dialog box were changed and the dialog box cancellation can
    // proceed.  This method is called by the onCmdCancel() message handler.
    // If the derived class defines its own message handler for the Cancel
    // button but still needs to perform the standard bailout checks, it
    // should call this method in the handler.
    // This method is also called by i_getModifiedDialogs used in CancelAllForms.
    bool bailout();

    virtual void reject();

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

    // Data members

    QObjectList transitions;           ///< 376 State transitions.


private:

    SAMGuiMode* guiMode;            ///< 400, 50 Host mode.

    struct EditorMapNode
    {
        const QObject* keyword;
        int i, j;
        QWidget* widget;
        EditorMapNode* next;
    };

    EditorMapNode* editorList; // 408, 51
};


#endif  // #ifdef afxI_SAMDataDialog_h