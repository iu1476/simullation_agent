/* -*- mode: c++ -*- */
#ifndef ubiExportInpFileForm_h
#define ubiExportInpFileForm_h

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
class SAMBoolKeyword;
class SAMTupleKeyword;

/// File filter types
enum
{
    UBI_EXPORTFILEFILTER_INP = 0,   ///< "Abaqus Export File(*.inp)"
};

class ubiExportInpFileForm : public SAMForm
{

    Q_OBJECT

public:

    /// Constructor.
    ubiExportInpFileForm(
        SAMGuiObjectManager *owner,     // Owner widget
        uint opts = 0                 // Filtering options.
    );

    /// Destructor.
    ~ubiExportInpFileForm();

    /// exports the current model file.
    void exportInpFile( const QString &name);

protected:
    /// Constructs the associated dialog.
    SAMDialog * getFirstDialog();

    /// Sends commands and checks whether they completed successfully.
    /// If not, posts a dialog with an error message.
    bool issueCommands(bool writeToReplay = true, bool writeToJournal = false);

    /// Configure keywords.
    bool doCustomPreprocessing();

    // Returns true if we are going to export an inp file.
    bool exportingInp(const QString& fileName);

    // Updates the MRU file list in the file toolset.
    void doCustomTasks();

private:

    bool exportInp();

    /// Undefined copy constructor (this class has no copy semantics).
    ubiExportInpFileForm(const ubiExportInpFileForm&);

    /// Undefined assignment operator (this class has no copy semantics).
    ubiExportInpFileForm& operator=(const ubiExportInpFileForm&);

    /// Data members
    SAMGuiCommand         *m_createJobCmd;       //184, 23 ///< Job() command.
    SAMGuiCommand         *m_exportInpFileCmd;       //192, 24 ///< writeInput() command.
    SAMStringKeyword      *m_modelNameKw;        //200, 25 /< Path keyword.
    SAMStringKeyword      *m_pathNameKw;     //208, 26 ///< Path keyword for model file.
    SAMBoolKeyword        *m_abaqusDataKw;     //208, 26 ///< export abaqus Data keyword.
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
    QString               m_exportInpFileType;   //328, 41; 336, 42 ///< Type of file to be exported ("inp"). Used with exportInpFile().
};


#endif  // ubiExportModelFileForm_h
