/* -*- mode: c++ -*- */
#ifndef SAMPromptArea_h
#define SAMPromptArea_h

// Includes

// Begin local includes
#include <SQTIAPI.h>
#include <QString>
#include <QWidget>
#include <QHBoxLayout>
#include <QObjectList>
#include <cowList.h>
#include <qryGProxy.h>

// Forward declarations
class SAMMenuItem;
class QPushButton;
class QLabel;
class QIcon;
class QMenu;
class QAction;

/// Callback signature to handle cancel, backup, done, optional btns, and MB3 popup options.
typedef void (*PromptCBProc)(	///< Callback procedure.
    void*,		///< Client data.
    void*		///< Callback data.
    );

typedef void* voidP;
COWLIST_DECL(PromptCBProc, PromptProcListType)

/**
 *  This class constructs the components of the prompt area.
 *  They include:
 *    a horizontal frame containing the backup and cancel buttons(procControlArea),
 *    a prompt label,
 *    a horizontal frame for input widgets (input area),
 *    a series of optional buttons,
 *    a popup pane for handling of MB3 actions.
 */
class SQTIAPI SAMPromptArea : public QWidget
{
public:
    Q_OBJECT
public:

    /// Constructor.
    SAMPromptArea(
        QWidget* p, 		///< Parent container.
        const int maxOptionalBtns = 4	///< Max number of optional buttons.
    );

    /// Destructor.
    ~SAMPromptArea();

    // Interface for handling prompts.

    /// Erases the prompt string.
    void clearPrompt();

    /// Sets the prompt string.
    ///< Prompt string.
    void setPrompt(const QString& newPrompt);

    // Interface for showing and hiding prompt area components.

    /// Shows the button area containing the backup and cancel buttons.
    void showProcControlArea();

    /// Hides the button area containing the backup and cancel buttons.
    void hideProcControlArea();

    /// Shows the MB3 popup menu.
    void showPopupMenu() { popupMenuIsAvailable = true; }

    /// Hides the MB3 popup menu.
    void hidePopupMenu() { popupMenuIsAvailable = false; }

    /// List of composite containers provided by FOX.
    enum CompositeType
    {
        MATRIX,	    ///< create an FXMatrix
        HORIZONTAL_FRAME    ///< Create QHBoxLayout
    };

    /// Overlays a container on the middle input area of the prompt area.
    QWidget* overlayInputArea(
        CompositeType type,		///< Type of container to construct.
        uint opts			///< Container options.
    );

    /// Overlays a container over the entire prompt area.
    QWidget* overlayPromptArea(
        CompositeType type		///< Type of container to construct.
    );

    /// Sets a callback action for a specific option button using callback.
    void setOptionalButtonAction(
        int btnNum,			///< Option button number to be set.
        PromptCBProc cb,		///< Callback to handle the option button.
        void* cbData,			///< Client data.
        const QString& label,	///< Button label.
        const QString& alias,         ///< Button alias.
        QIcon* icon = NULL		///< Button icon.
    );

    /// Sets a callback action for a specific option button using target/selector.
    void setOptionalButtonAction(
        int btnNum,			///< Option button number to be set.
        QObject* tgt,			///< Message target of the option button.
        QByteArray sel,			///< Message ID.
        const QString& label,	///< Button label.
        const QString& alias,         ///< Button alias.
        QIcon* icon = NULL		///< Button icon.
    );

    /// Sets the action for the backup button
    void setBackupProc(
        PromptCBProc cb,		///< Callback procedure.
        void* cbData			///< Client data.
    );

    /// Sets the action for the cancel button
    void setCancelProc(
        PromptCBProc cb,		///< Callback procedure.
        void* cbData			///< Client data.
    );

    /// Sets the action for the MB2 commit.
    void setDoneProc(
        PromptCBProc cb,		///< Callback procedure.
        void* cbData			///< Client data.
    );

    /// Sets the handler for key strokes.
    void setKeyHandler(
        QObject* handler               ///< Handler for key strokes.
    );

    /// Add a button to the top portion of the MB3 popup menu.
    void appendPopupGroup1(
        const QString& btnLabel,///< Button label.
        const QString& btnAlias,///< Button alias.
        QIcon* btnIcon,	 ///< Icon for button.
        PromptCBProc cbProc,	 ///< Callback procedure.
        void* cbData		 ///< Client data.
    );

    /// Remove a button from the top portion of the MB3 popup menu.
    void removePopupGroup1(
        const QString& btnLabel,	///< Button labels.
        QIcon* btnIcon = 0		///< Icons for button.
    );


    /// Add a procedure mode installer to an mb3 popup btn
    void appendMB3Installer(
        QObject* tgt,			///< Message target of the mb3 button.
        QByteArray sel,			///< Message ID.
        const QString& label,	///< Button label.
        const QString& alias,       ///< Button alias.
        QIcon* icon = NULL		///< Button icon.
    );

    /// Remove a button from the top portion of the MB3 popup menu.
    void removeMB3Installer(
        const QString& btnLabel,	///< Button labels.
        QIcon* btnIcon = 0		///< Icons for button.
    );
    /// Add a button to the bottom portion of the MB3 popup menu.
    void appendPopupGroup2(
        const QString& btnLabel,	///< Button label.
        const QString& btnAlias,     ///< Button alias.
        QIcon* btnIcon,		///< Button icons.
        PromptCBProc cbProc,	///< Callback procedure.
        void* cbData		///< Client data.
    );

    /// Remove a  button from the bottom portion of the MB3 popup menu.
    void removePopupGroup2(
        const QString& btnLabel,	///< Button labels.
        QIcon* btnIcon = 0		///< Icons for button.
    );

    /// Add a button to the context-sensitive portion of the MB3 popup menu.
    void appendMB3Context(
        const QString& label,
        QIcon* icon,
        const QString& alias,
        QObject* tgt,
        uint sel,
        bool isDefault = false
    );

    /// Add a separator to the context-sensitive portion of the MB3 popup menu.
    void appendMB3ContextSeparator();

    /// Remove all items from the context-sensitive portion of the MB3 popup menu.
    void removeMB3Context();

    /// Resize the MB3 popup menu to accomodate all items.
    void resizePopup();

    /// Returns true if currently showing the MB3 popup.
    bool popupMenuShown() const;

    /// Tells the prompt area that the viewport is grabbing the mouse.
    void setViewportGrab(bool tf);

    /** @name For Internal Use Only */
    //@{

        /// Sets the name of the current procedure mode.
    void i_setModeName(
        const QString& modeNm	    ///< Name of the current procedure mode.
    );

    /// Returns the name of the current procedure mode.
    const QString& i_getModeName() const
    {
        return modeName;
    }

public slots:
    // Message handlers for button activation

    /// Handles backup button and popup backup button press.
    void i_onCmdBackup();

    /// Handles cancel button and popup cancel button press.
    void i_onCmdCancel();

    /// Handles buttons pressed in group 1 of popup menu.
    int i_onCmdPopupGrp1(QObject*, uint, void*);

    /// Handles buttons pressed in group 2 of popup menu.
    int i_onCmdPopupGrp2(QObject*, uint, void*);

    /// Handles optional button activation.
    void i_onCmdOptionalBtn();

    /// Handles MB1 button double click.
    int i_onLeftBtnDoubleClick(QObject*, uint, void*);

    /// Handles MB2 button release.
    void i_onMiddleBtnRelease();

    /// Handles MB2 button press.
    void i_onMiddleBtnPress();

    /// Handles MB3 button release.
    int i_onRightBtnRelease(QObject*, uint, void*);

    /// Handles MB3 button press.
    int i_onRightBtnPress(QObject*, uint, void*);

    /// Handles hot-key press.
    int i_onCmdKeyPress(QObject*, uint, void*);

    /// Retarget the backup button and mb3 backup
    void i_retargetBackup(QObject*, uint);

    /// Retarget the cancel button and mb3 cancel
    void i_retargetCancel(QObject*, uint);

    /// Restore the original target/selector of the backup button and mb3 backup
    void i_restoreBackup();

    /// Restore the original target/selector of the cancel button and mb3 cancel
    void i_restoreCancel();

    //@}

private:

    /// Undefined copy constructor (this class does not have copy semantics).
    SAMPromptArea(const SAMPromptArea& source);

    /// Undefined assignment operator (this class does not have copy semantics).
    SAMPromptArea& operator=(const SAMPromptArea& source);

    // Members

    /// List of option button pointers.
    QPushButton** optionalBtns; // 256, 32

    QPushButton* backupBtn; // 264, 33

    /// Pointer to the cancel button.
    QPushButton* cancelBtn; // 272, 34

    /// Label for prompt string.
    QLabel* promptLabel; // 280, 35

    /// Container that can be overlayed for input.
    QWidget* inputArea; // 288, 36

    /// Container widget for Backup and Cancel buttons.
    QWidget* procControlArea; // 296, 37

    /// Backup button in the popup menu.
    QAction* popupBackupBtn; // 304, 38

    /// Cancel button in the popup menu.
    QAction* popupCancelBtn; // 312, 39

    /// Buttons in group 1 of popup menu.
    QObjectList popupGrp1Btns; // 344

    /// Buttons in group 2 of popup menu.
    QObjectList popupGrp2Btns; // 368

    /// Buttons in group 2 of popup menu.
    QObjectList installerBtns; // 392

    /// Buttons in the context-sensitive group of popup menu.
    QObjectList contextBtns; // 416

    /// Separator for group 1 in the popup menu.
    QAction* popupSeparator1; // 440, 55

    /// Separator for group 2 in the popup menu.
    QAction* popupSeparator2; // 448, 56

    /// Separator for group 2 in the popup menu.
    QAction* installerSeparator; // 456, 57

    /// Separator for context-sensitive group in the popup menu.
    QAction* contextSeparator;

    // Button in the context-sensitive group that will be activated when
    // the user double clicks.
    QWidget* defaultContextBtn;

    /// MB3 Popup menu pane.
    QMenu* popupMenu; // 488, 61

    /// Handler of the hot-key press events.
    QObject* keyHandler;

    /// Callback for the backup button.
    PromptCBProc backupProc; // 504, 63

    /// Callback for the cancel button.
    PromptCBProc cancelProc;  // 512, 64

    /// Callback for the MB2 commit.
    PromptCBProc doneProc; // 520, 65

    /// List of callback procedures for the optional buttons.
    PromptCBProc* optionalBtnsProc; // 536, 67

    /// List of callback procedures for group 1 popup menu buttons.
    PromptProcListType popupGrp1Procs;

    /// List of callback procedures for group 2 popup menu buttons.
    PromptProcListType popupGrp2Procs; // 576

    /// Client data for the backup button.
    void* backupProcData; // 608, 76

    /// Client data for the cancel button.
    void* cancelProcData; // 616, 77

    /// Client data for the MB2 commit.
    void* doneProcData; // 624, 78

    /// List of client data for the optional buttons.
    void** optionalBtnsProcData; // 640, 80

    /// List of client data for buttons in group 1 of the MB3 popup menu.
    DataListType popupGrp1ProcData;

    /// List of client data for buttons in group 2 of the MB3 popup menu.
    DataListType popupGrp2ProcData; // 680

    /// Number of optional buttons.
    const int numOptionalBtns; // 712, 178

    /// Flag indicating if MB3 popup menu is available.
    bool popupMenuIsAvailable; // 716

    /// Flag indicating if the backup and cancel buttons are showing.
    bool procControlAreaIsShown; // 717

    /// Flag indicating that the viewport is grabbing the mouse.
    bool viewportGrab; // 718

    /// Name of the current procedure mode.
    QString modeName; // 720, 90; 728, 91

    /// Icons for backup and cancel buttons.  Need to be deleted.
    QIcon* backupIcon;
    QIcon* cancelIcon;
};


#endif  // #ifdef SAMPromptArea_h