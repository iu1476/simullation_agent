/* -*- mode: c++ -*- */
#ifndef ubiExportBdfFileForm_h
#define ubiExportBdfFileForm_h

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
    UBI_EXPORTFILEFILTER_BDF = 0,    ///< "Nastran Export File(*.bdf)".
};

class ubiExportBdfFileForm : public SAMForm
{

    Q_OBJECT
public:

    /// Constructor.
    ubiExportBdfFileForm(
        SAMGuiObjectManager *owner,     // Owner widget
        uint opts = 0                 // Filtering options.
    );

    /// Destructor.
    ~ubiExportBdfFileForm();

    /// exports the current model file.
    void exportBdfFile( const QString &name);

protected:
    /// Constructs the associated dialog.
    SAMDialog * getFirstDialog();

    /// Sends commands and checks whether they completed successfully.
    /// If not, posts a dialog with an error message.
    bool issueCommands(bool writeToReplay = true, bool writeToJournal = false);

    /// Configure keywords.
    bool doCustomPreprocessing();

    // Returns true if we are going to export an bdf file.
    bool exportingBdf(const QString& fileName);

    // Updates the MRU file list in the file toolset.
    void doCustomTasks();

private:

    bool exportBdf();

    /// Undefined copy constructor (this class has no copy semantics).
    ubiExportBdfFileForm(const ubiExportBdfFileForm&);

    /// Undefined assignment operator (this class has no copy semantics).
    ubiExportBdfFileForm& operator=(const ubiExportBdfFileForm&);

    /// Data members
    SAMGuiCommand         *m_exportBdfFileCmd;       //192, 24 ///< WriteToBdf() command.
    SAMStringKeyword      *m_modelNameKw;        //200, 25 /< Path keyword.
    SAMStringKeyword      *m_pathNameKw;     //208, 26 ///< Path keyword for model file.
    SAMTupleKeyword       *m_pathNamesKw;    //216, 27 ///< Path keyword for model files.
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
    QString               m_exportBdfFileType;   //328, 41; 336, 42 ///< Type of file to be exported ("bdf"). Used with exportBdfFile().
};


#endif  // ubiExportModelFileForm_h
