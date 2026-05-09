/* -*- mode: c++ -*- */
#ifndef ubiOpenFileForm_h
#define ubiOpenFileForm_h

// Begin local includes
#include <SAMForm.h>
// End local includes
// Forward declarations
class SAMBoolKeyword;
class SAMFileDialog;
class SAMGuiCommand;
class SAMIntTarget;
class SAMObjectKeyword;
class SAMStringKeyword;
class SAMTupleKeyword;

/// File filter types
enum
{
    UBI_FILEFILTER_ALL = 0,          ///< "Model Database (*.sam)\nOutput Database (*.odb*)"
    UBI_FILEFILTER_ODB = 0x01000000, ///< "Output Database (*.h5*)"
    UBI_FILEFILTER_SAM = 0x02000000  ///< "Model Database (*.sam)".
};

class ubiOpenFileForm : public SAMForm
{

    Q_OBJECT

public Q_SLOTS:

    int onCmdCommit(int);
    void onCmdOpenMdb();
public:

    /// Constructor.
    ubiOpenFileForm(
        SAMGuiObjectManager *owner,     // Owner widget
        uint opts = 0                 // Filtering options.
    );

    /// Destructor.
    ~ubiOpenFileForm();

    /// Opens the given database file.  The type of the file is given via the
    /// 2nd argument, which is "odb", "cae", or "" (type to be determined by
    /// the file extension).
    void openFile( const QString &name, const QString &type );

protected:
    /// Constructs the associated dialog.
    SAMDialog* getFirstDialog();

    /// Sends commands and checks whether they completed successfully.
    /// If not, posts a dialog with an error message.
    bool issueCommands(bool writeToReplay = true, bool writeToJournal = false);

    /// Configure keywords.
    bool doCustomPreprocessing();

    // Returns true if we are going to open a file.
    bool openingOdb() const;

    // Updates the MRU file list in the file toolset.
    void doCustomTasks();

private:

    bool openMdb();
    bool openOdb();

    /// Data members
    SAMGuiCommand         *m_openFileCmd;       //192, 24 ///< openMdb() or openOdb() command.m_modelNameKw
    SAMStringKeyword      *m_pathNameKw;        //200, 25 /< Path keyword.
    SAMStringKeyword      *m_odbPathNameKw;     //208, 26 ///< Path keyword for ODB files.
    SAMTupleKeyword       *m_odbPathNamesKw;    //216, 27 ///< Path keyword for ODBs
    SAMBoolKeyword        *m_readOnlyKw;        //224, 28 ///< Read only state.
    SAMBoolKeyword        *m_appendToLyrsKw;    //232, 29 ///< Append to layers state.

    SAMGuiCommand         *m_setValuesCmd;      //240, 30 ///< Command setting current display object.
    SAMObjectKeyword      *m_displayedObjectKw; //248, 31 ///< Object to display.

    SAMFileDialog         *m_fileDB;            //256, 32 ///< File dialog box.

    QString               m_pathString;        // 264, 33; 272, 34 ///< Path string.
    QStringList           m_patternList;       // 280, 35; 288, 36 ///< Pattern list.
    SAMIntTarget          *m_currentPatternTgt; //296, 37 ///< Target for current pattern.
    QString               m_readOnlyPattern;   //304, 38;312, 39 ///< Pattern used to trigger display of read-only button.
    uint                  m_filterTypes;       //320, 80; ///< File filter types flag.
    QString               m_openingFileType;   //328, 41; 336, 42 ///< Type of file to be opened ("h5", "sam", or ""). Used with openFile().

	QTimer* pathUpdateTimer; 
	QString lastKnownPath;

private slots:
	void updateDefaultPath();
};



#endif  // ubiOpenFileForm_h
