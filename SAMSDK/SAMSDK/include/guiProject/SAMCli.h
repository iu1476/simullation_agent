#ifndef SAMCli_h
#define SAMCli_h

#include <SQTIAPI.h>
#include <QTextEdit>

// signature of static method supplied for registered qry notification
typedef void (*CliCBProc)(	// callback procedure
    void*,		            // client data -  this ptr
    const QString&	        // string entered
    );

class SQTIAPI SAMCli : public QTextEdit
{
    Q_OBJECT
public:
    SAMCli(QWidget* parent = nullptr);
    virtual ~SAMCli();

public:

    /// Command message handler.
    void onCommand(QString cmd);

    /// Keypress message handler.
    virtual void keyPressEvent(QKeyEvent* e) override;

    /// Left And Middle button press message handler.
    virtual void mousePressEvent(QMouseEvent* e) override;

    /// Focus In message handler.
    virtual void focusInEvent(QFocusEvent* e) override;

	virtual void inputMethodEvent(QInputMethodEvent* e) override;

	virtual void contextMenuEvent(QContextMenuEvent* e) override;
    /// Processes the up arrow press.
    void onUpArrow();

    /// Processes the down arrow press.
    void onDownArrow();

    /// Processes the TAB key press.
    void onTab(QKeyEvent* e);

protected:
    void insertFromMimeData(const QMimeData* source) override;

public:
    ///  Adds a callback for notification of commands entered.
    void addCliCallback(
        CliCBProc callBack,	///< CLI callback supplied
        void* ptr		///< Client data for the CLI callback (this ptr).
    );

    /// Writes a string to the command area
    void writeToCommandArea(const QString& msg);

    /// Sets focus inside text area when CLI tab is selected
    void setCliFocus();

    /// Allow direct calls to the callback for special cases (prompts)
    void callCliCallback(const QString& empty);

    /// Release next command when handling multi-line paste
    void releaseNextCmd();

protected:
    /// Set cursor based upon current position.
    void setCursorForPos();

    /// Return false and beep if cursor not on cmd line
    bool onCommandLine();

private:
    // Undefined
    SAMCli(const SAMCli& source);
    SAMCli& operator=(const SAMCli& source);

private:
    //Test whether the cursor is in the edition zone
    bool isInEditionZone();
    //Test whether the selection is in the edition zone
    bool isSelectionInEditionZone();

    //Replace current command with a new one
    void replaceCurrentCommand(const QString& newCommand);
private:
    // Member data

    /// CLI callback procedure.
    CliCBProc cliCallback; // 600, 75

    /// Client data for CLI callback.
    void* cliCbData; // 608, 76

    /// The number identifying the command in the command history.
    int commandLineNum; // 616, 154

    /// Command history list.
    QString* commandList; // 624, 78

    /// The number of commands entered.
    int numCommands; // 632, 158

    /// Maximum size of the command history.
    int maxCommands; // 636, 159

    /// Track the size of the read-only text area.
    int currentLength; // 640, 160

    /// Store default color of text widget
    uint dfltColor; // 644, 161

    /// Text from a multi-line paste
    QString multiText; // 648, 81; 656, 82

    // Completion parameters, used for TAB completion
    QString completionString; // 664, 83; 672, 84
    int completeState; // 680, 170
    bool completeNew; // 684
};

#endif