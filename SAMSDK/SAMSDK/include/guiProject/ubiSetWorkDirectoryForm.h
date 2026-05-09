/* -*- mode: c++ -*- */
#ifndef ubiSetWorkDirectoryForm_h
#define ubiSetWorkDirectoryForm_h

// Begin local includes
#include <SAMForm.h>
#include <QRegularExpression>
// End local includes
// Forward declarations
class SAMBoolKeyword;
class SAMFileDialog;
class SAMGuiCommand;
class SAMIntTarget;
class SAMObjectKeyword;
class SAMStringKeyword;
class SAMTupleKeyword;

class ubiSetWorkDirectoryForm : public SAMForm
{

    Q_OBJECT

public:
    /// Constructor.
    ubiSetWorkDirectoryForm(
        SAMGuiObjectManager *owner,     // Owner widget
        uint opts = 0                 // Filtering options.
    );

    /// Destructor.
    ~ubiSetWorkDirectoryForm();

    /// sets the work directory.
    void setWorkDirectory( const QString& workDirectory);

protected:
    /// Constructs the associated dialog.
    SAMDialog * getFirstDialog();

    /// Sends commands and checks whether they completed successfully.
    /// If not, posts a dialog with an error message.
    bool issueCommands(bool writeToReplay = true, bool writeToJournal = false);

    /// Configure keywords.
    bool doCustomPreprocessing();

    // Returns true if we are going to set the work directory.
    bool setingWorkDirectory(const QString& workDirectory);

    // Updates the MRU file list in the file toolset.
    void doCustomTasks();

	bool containsChinese(const QString& path) 
	{
		QRegularExpression re(u8"[\u4e00-\u9fa5]");
		return re.match(path).hasMatch();
	}

private:
    /// Undefined copy constructor (this class has no copy semantics).
    ubiSetWorkDirectoryForm(const ubiSetWorkDirectoryForm&);

    /// Undefined assignment operator (this class has no copy semantics).
    ubiSetWorkDirectoryForm& operator=(const ubiSetWorkDirectoryForm&);

    /// Data members
    SAMGuiCommand         *m_setWorkDirectoryCmd;       //192, 24 ///< chdir() command.
    SAMStringKeyword      *m_workDirectoryKw;        //200, 25 /< Work Directory keyword.
    SAMBoolKeyword        *m_readOnlyKw;        //224, 28 ///< Read only state.
    SAMBoolKeyword        *m_appendToLyrsKw;    //232, 29 ///< Append to layers state.

    SAMGuiCommand         *m_setValuesCmd;      //240, 30 ///< Command setting current display object.
    SAMObjectKeyword      *m_displayedObjectKw; //248, 31 ///< Object to display.

    SAMFileDialog         *m_fileDB;            //256, 32 ///< File dialog box.

    QString               m_pathString;        // 264, 33; 272, 34 ///< Path string.
    QStringList           m_patternList;       // 280, 35; 288, 36 ///< Pattern list.
    SAMIntTarget          *m_currentPatternTgt; //296, 37 ///< Target for current pattern.
    QString               m_readOnlyPattern;   //304, 38;312, 39 ///< Pattern used to trigger display of read-only button.
    uint                  m_Options;       //320, 80; ///< File filter types flag.
};
#endif  // ubiSetWorkDirectoryForm_h
