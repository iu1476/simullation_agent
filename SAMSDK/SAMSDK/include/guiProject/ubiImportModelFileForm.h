/* -*- mode: c++ -*- */
#ifndef ubiImportModelFileForm_h
#define ubiImportModelFileForm_h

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
    UBI_FILEFILTER_MODEL = 0, ///< "Abaqus Input File(*.inp)\nNastran Input File(*.bdf)"
    UBI_FILEFILTER_INP = 0x01000000,   ///< "Abaqus Input File(*.inp)"
    UBI_FILEFILTER_BDF = 0x02000000,    ///< "Nastran Input File(*.bdf)".
};

class ubiImportModelFileForm : public SAMForm
{

    Q_OBJECT
public:
    friend class ubiImportBdfFileDB;

public Q_SLOTS:

public:

    /// Constructor.
    ubiImportModelFileForm(
        SAMGuiObjectManager *owner,     // Owner widget
        uint opts = 0                 // Filtering options.
    );

    /// Destructor.
    ~ubiImportModelFileForm();

    /// imports the given model file.  The type of the file is given via the
    /// 2nd argument, which is "inp", "bdf", or "" (type to be determined by
    /// the file extension).
    void importModelFile( const QString &name, const QString &type );

protected:
    /// Constructs the associated dialog.
    SAMDialog * getFirstDialog();

    SAMDialog* getNextDialog(SAMDialog* previousDialog);

    /// Sends commands and checks whether they completed successfully.
    /// If not, posts a dialog with an error message.
    bool issueCommands(bool writeToReplay = true, bool writeToJournal = false);

    /// Configure keywords.
    bool doCustomPreprocessing();

    // Returns true if we are going to import an inp file.
    bool importingModel(const QString& fileName);

    // Updates the MRU file list in the file toolset.
    void doCustomTasks();

private:

    bool importInp();
    bool importBdf();

    /// Undefined copy constructor (this class has no copy semantics).
    ubiImportModelFileForm(const ubiImportModelFileForm&);

    /// Undefined assignment operator (this class has no copy semantics).
    ubiImportModelFileForm& operator=(const ubiImportModelFileForm&);

    /// Data members
    SAMGuiCommand         *m_importModelFileCmd;       //192, 24 ///< ModelFromInputFile() or ModelFromNastranInputFile() command.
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
    QString               m_importingModelFileType;   //328, 41; 336, 42 ///< Type of file to be opened ("inp", "bdf", or ""). Used with importModelFile().
    SAMStringKeyword      * m_bdfCbarKw;        //344, 43 /< Type of cbar keyword.
	SAMStringKeyword      * m_bdfCtri3Kw;        //352, 44 /< Type of ctri3 keyword.
    SAMStringKeyword      * m_bdfCquad4Kw;        //360, 45 /< Type of cquad4 keyword.

    SAMDialog* m_bdfImportDB;

};


#endif  // ubiImportModelFileForm_h
