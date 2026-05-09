/* -*- mode: c++ -*- */
#ifndef SAMDialog_h
#define SAMDialog_h


// Includes

// Begin local includes
#include <SQTIAPI.h>
#include <QDialog>
#include <QButtonGroup>
#include <QVBoxLayout>

#include <cowListInt.h>


// Forward declarations
class SAMAliasMap;
class QDockWidget;

/// Flags for dialog box options.
enum
{
    DIALOG_ACTIONS_BOTTOM = 0,          ///< Creates the action area horizontally at the bottom of the dialog box.
    DIALOG_ACTIONS_RIGHT = 0x01000000, ///< Creates the action area vertically at the right side of the dialog box.
    DIALOG_ACTIONS_NONE = 0x02000000, ///< Do not create the action area.
    DIALOG_ACTIONS_SEPARATOR = 0x04000000, ///< Creates a separator in the action area.

    DIALOG_UNPOST_DELETE = 0,          ///< Deletes the dialog box when unposted.
    DIALOG_UNPOST_DESTROY = 0x08000000, ///< Destroys the dialog box when unposted.
    DIALOG_UNPOST_NOTHING = 0x10000000, ///< Do nothing when unposted.

    DIALOG_NORMAL = DIALOG_ACTIONS_BOTTOM   ///< Default dialog box options.
};


/**
 *  This class is the base class for all Abaqus GUI Toolkit dialog boxes.
 */
class SQTIAPI SAMDialog : public QDialog
{
    Q_OBJECT
public:
    /// Destructor.
    virtual ~SAMDialog();
protected:

    /// Constructor that creates a dialog box that always occludes the main window
    /// when overlapping with the main window.
    SAMDialog(
        const QString& title,       ///< Title string.
        uint actionButtonIds,       ///< ID's of action buttons to be created.
        uint opts = DIALOG_NORMAL   ///< Options and hints.
    );

    /// Constructor that creates a dialog box that always occludes its owner widget
    /// when overlapping with the widget.
    SAMDialog(
        QWidget* owner,                ///< Owner widget.
        const QString& title,          ///< Title string.
        uint actionButtonIds,     ///< ID's of action buttons to be created.
        uint opts = DIALOG_NORMAL                      ///< Options and hints.
    );

    /// Constructor that creates a dialog box that may be occluded by any other
    /// windows of the application.
    SAMDialog(
        QApplication* app,                              ///< Application.
        const QString& title,                           ///< Title string.
        uint actionButtonIds,                           ///< ID's of action buttons to be created.
        uint opts = DIALOG_NORMAL                       ///< Options and hints.
    );

private:

    /// Undefined copy constructor (this class has no copy semantics).
    SAMDialog(const SAMDialog&);

    /// Undefined assignment operator (this class has no copy semantics).
    SAMDialog& operator=(const SAMDialog&);

public:
    enum
    {
        ID_NONE,
        ID_CLICKED_OK,                         ///< OK button ID.
        ID_CLICKED_CONTINUE,                   ///< Contiue button ID.
        ID_CLICKED_YES,                        ///< Yes button ID.
        ID_CLICKED_YES_TO_ALL,                 ///< Yes to All button ID.
        ID_CLICKED_APPLY,                      ///< Apply button ID.
        ID_CLICKED_DEFAULTS,                   ///< Defaults button ID.
        ID_CLICKED_NO,                         ///< No button ID.
        ID_CLICKED_CANCEL,                     ///< Cacncel button ID.
        ID_CLICKED_DISMISS,                    ///< Dismiss button ID.
        ID_LAST
    };

    enum ButtonID
    {
        NONE = 0,
        APPLY = 1 << 0,  ///< Adds an Apply button to action area.
        CANCEL = 1 << 1,  ///< Adds a Cancel button to action area.
        CONTINUE = 1 << 2,  ///< Adds a Continue button to action area.
        DEFAULTS = 1 << 3,  ///< Adds a Defaults button to action area.
        DISMISS = 1 << 4,  ///< Adds a Dismiss button to action area.
        NO = 1 << 5,  ///< Adds a No button to action area.
        OK = 1 << 6,  ///< Adds an OK button to action area.
        YES = 1 << 7,  ///< Adds a Yes button to action area.
        YES_TO_ALL = 1 << 8   ///< Adds a Yes to All button to action area.
    };
    /// Creates the dialog box.
    virtual void create();

    /// Posts the dialog box.
    virtual void show();
    virtual void hide();

    /// Posts the dialog box as a modal dialog box.  The dialog box is centered against the
    /// given widget or its owner widget if 0 is given.
    virtual void showModal(
        /*donot need
        QWidget* occludedWindow = 0    ///< Widget to be occluded (0 for the owner widget).
        */
    );

    /// Sets the object to be notified when the dialog box is unposted.
    void setOnPopdownTarget(
        QObject* target                ///< Object to be notified when the dialog box is unposted.
    )
    {
        onPopdownTarget = target;
    }

    /// Sets the persistent attributes of the dialog box.
    virtual void setPersistentAttributes(
        const QString& attrs           ///< Attributes.
    );

    /// Returns the persistent attributes of the dialog box.
    virtual QString getPersistentAttributes() const;

    /* donnot need
    /// Returns the widget that will receive the initial focus.
    QWidget* getInitialFocusWidget() const;
    
    /// Sets the widget that will receive the initial focus.
    void setInitialFocusWidget(
        QWidget* w             ///< Widget that will receive the initial focus.
    );*/

    /// Sets the minimum size of the dialog box.
    virtual void setMinimumSize(
        int width,            ///< Minimum width.
        int height            ///< Minimum height.
    );

    /// Returns the minimum width of the dialog box.
    int getMinimumWidth() const { return minWidth; }

    /// Returns the minimum height of the dialog box.
    int getMinimumHeight() const { return minHeight; }

public slots:
    // Message handler for standard actions in button group
    virtual void onActionButtonClicked(int);
    /// Handles the error that occurs when the given keyword or target contains
    /// invalid contents.  This method will select the contents of the widget
    /// that has the keyword or target as its message target.
    virtual void onKeywordError(
        const QObject* kwd     ///< Object that contains invalid contents.
    );

    /// Handles the error that occurs when the given tuple keyword or target
    /// contains an invalid element.  This method will select the contents of
    /// the widget that has the keyword or target as its message target.
    virtual void onTupleError(
        const QObject* tupleKwd, ///< Object that contains invalid element.
        int index               ///< Element index.
    );

    /// Handles the error that occurs when the given table keyword or target
    /// contains an invalid element.  This method will select the contents of
    /// the widget that has the keyword or target as its message target.
    virtual void onTableError(
        const QObject* tableKwd, ///< Object that contains invalid element.
        int row,                ///< Row index.
        int col                 ///< Column index.
    );

    // Message handler for performing tasks after the user invokes the Close
    // function on the window manager decoration.
    int onClose();

    // Message handler for unposting the dialog box after the user presses the
    // Dismiss, Cancel, or No button.  The derived class should define its own
    // message handler(s) for the Dismiss, Cancel, and No button if more tasks
    // need to be performed when these buttons are pressed.
    virtual int onCmdDismiss();

    // Message handler for handling double-clicks on list widgets in the
    // dialog box.  It will invoke the Apply button of the dialog box.  If the dialog box
    // has no Apply button, it will invoke the OK button.  If the dialog box has
    // no OK button, no action is performed.
    int onDoubleClicked();

    // Message handler for supporting the context-sensitive help initiated
    // by the F1 key.
    int onContextHelp();

    // Message handler for supporting closing the dialog box with the Alt+F4
    // key.
    int onKeyPress();

    // Message handler for supporting closing the dialog box with the Alt+F4
    // key.
    int onKeyRelease();

    // Message handler for replying query of minimum/maximum size information.
    int onGetMinMaxInfo();

    // Message handler for handling dialog box geoemtry configurations.
    int onConfigure();
public:

	void hideEvent(QHideEvent *event) override;
	void showEvent(QShowEvent *event) override;

public:
    /// Performs checks to determine whether it is OK to cancel the dialog box.
    /// The implementaton of this class always returns true, and the derived
    /// class should reimplement this method to perform specific checks.
    virtual bool bailout();

    /// Returns true if any modal dialog box is posted.
    static bool isModalDialogPosted();

    /// Returns true if the given object is used as the message target by one
    /// of the widgets in the dialog box.
    virtual bool isTargetUsed(const QObject* tgt);

    static void i_hideAllDialogs();
    static void i_showAllDialogs();

    static void i_finalizePtrs();

    static void i_setIconic();

    static void i_setHelpInterface(QObject* help);

    static void i_setInternalPositionOffset(int xOffset, int yOffset);

protected:

    /// Adds a standard action button in the action area of the dialog box.
    ///< Button ID.
    QAbstractButton* appendActionButton(ButtonID buttonID);

    /// Adds a custom action button in the action area of the dialog box.
    ///< Label string.
    QAbstractButton* appendActionButton(
        const QString& text,
        QObject* tgt,                  ///< Message target.
        uint idx                  ///< Message ID.
    );

    virtual QAbstractButton* createButton(
        QWidget* parent,
        const QString& text,
        const QIcon& icon,
        QObject* target,
        uint idx = 0
    ); 

    
    /// Creates an action area button.
    virtual QAbstractButton* createButton(
        QWidget* parent,
        const QString& text,
        QObject* target,
        uint idx = 0
        );

    /// Returns the action button with the specified message ID; returns 0 if
    /// none of the action buttons has the message ID.
    QAbstractButton* getActionButton(int id) const;

    /// Returns a list of widgets in the dialog box that use the given target as
    /// their message targets.
    QObjectList getWidgetsForTarget(const QObject* tgt);

    /// Selects the contents of the given widget.
    virtual void selectContents(
        QWidget* widget        ///< Widget to select.
    );

    /// Selects the element at the given index in the sequence of elements
    /// displayed by the given widget.
    virtual void selectTupleElement(
        QWidget* widget,       ///< Widget to select.
        int index             ///< Element index.
    );

    /// Selects the given (row,col) element in the 2D array of elements
    /// displayed by the given widget.
    virtual void selectTableElement(
        QWidget* widget,       ///< Widget to select.
        int row,              ///< Row index.
        int col               ///< Column index.
    );

    /// Makes sure that the widget is visible by selecting appropriate
    /// panels in tab books.
    void bringToTop(QWidget* widget);

    /// Returns true if the Close funtion on the window manager decoration can
    /// be invoked.
    bool isCloseFunctionAllowed();

    // Data members

    int minWidth;     ///< 272, 68 Minimum width.
    int minHeight;    ///< 276, 69 Minimum height.

    bool computePos;  ///< 280 true if the dialog box's position needs to be set programmatically.
    
private:
    struct ButtonData
    {
        ButtonID   buttonID;
        QString text;
        int messageID;
    };


    /// Pops up the dialog box with the given placement.  This method is defined as
    /// a virtual public method in the base class (FXTopWindow), but this class
    /// defines the method private intentionally becuase the class handles the
    /// dialog box placement differently.
    virtual void show(
        uint placement                ///< Placement option.
    );

   
    /// Adds the action area of the dialog box.
    void addActionArea(QWidget* parent);

    /// Adds the requested standard action buttons in the action area of the
    /// dialog box.
    QAbstractButton** addActionButtons(QWidget* parent);
    /*todo
    /// Returns the options for creating an action button.
    uint getActionButtonOptions() const;
    
    /// Adds the given button to the internal action button list.
    void addActionButtonToList(QAbstractButton* button);
    */
    /// Returns the default location for the given dialog box
    static void getNextDefaultLocation(int width, int height, int& x, int& y);

    /// Pops up the dialog box on nt when deiconifying.
    virtual void showOnDeiconify();

    /// Pops down the dialog box.
    virtual void hideOnIconify();

    /// Remove modal cursor when modal dialog box is hidden.
    static void removeModalCursor();

    /// Show modal cursor when dialog box is shown modal.
    static void showModalCursor();
    static void showModalCursorOnDialogs();

    // Data members

    static ButtonData stdActionBtnData[]; ///< Data for creating standard action buttons.
    
    /// List of dialogs to be lowered when doing iconified.
    static QObjectList* dialogs;
    static int         hidden;
    static cowListInt* needToLower;

protected:
    QVBoxLayout* mainLayout;
    QLayout* tableButtonLayout;
    QWidget* actionArea; ///< 288, 36 Action area widget.
    QButtonGroup* btnGroup; ///< 288, 36 Action area widget.
    uint actionBtnIds; // 296, 74
private:
    /*donot need
    bool isShownModal;                ///< 312, true if this dialog box is being shown modal.
    
    QWidget* occludedWin;              ///< 320, 40 Widget occluded by the dialog box when the dialog box is posted modally.  0 if the dialog box is not modal.

    QWidget* initialFocus;             ///< 328, 41 Widget that will receive the initial focus.
    */
    SAMDialog* dialogToPostOnPopup;     ///< 336, 42 Dialog box to post immediately after this dialog box is posted.
    bool isDialogToPostModal;           ///< 344, true if the dialog box to post immediately after this dialog box is posted is modal.
    QObject* onPopdownTarget;          ///< 352, 44 Object to be notified when the dialog box is unposted.

    bool ignoreConfigMsgs;  // 360 true if SEL_CONFIGURE messages should be ignored temporarily.
    int winDecXAdj;       // 364, 91 Adjustment for dialog box position (due to window decorations) in the X dir.
    int winDecYAdj;       // 368, 92 Adjustment for dialog box position (due to window decorations) in the Y dir.
    bool computeWinDecAdj;  // 372 true if adjustments for the dialog box's position need to be computed.

    static QObjectList* modalDialogs;
    static int  runningIconic;

    static QObject* helpInterface;
    static int s_winDecXAdj;
    static int s_winDecYAdj;

    uint actionOptions;

	QPoint initialPosition;
	bool savedPosition = false;

protected:
    QWidget* contentArea;
};


#endif  // #ifdef SAMDialog_h