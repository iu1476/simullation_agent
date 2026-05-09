/* -*- mode: c++ -*- */
#ifndef ubiExportH5FileForm_h
#define ubiExportH5FileForm_h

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
	UBI_EXPORTFILEFILTER_H5 = 0,    ///.H5".
};

class ubiExportH5FileForm : public SAMForm
{

	Q_OBJECT
public:

	/// Constructor.
	ubiExportH5FileForm(
		SAMGuiObjectManager *owner,     // Owner widget
		uint opts = 0                 // Filtering options.
	);

	/// Destructor.
	~ubiExportH5FileForm();

	/// exports the current model file.
	void exportH5File(const QString &name);

protected:
	/// Constructs the associated dialog.
	SAMDialog * getFirstDialog();

	bool issueCommands(bool writeToReplay = true, bool writeToJournal = false);

	bool doCustomPreprocessing();

	bool exportingH5(const QString& fileName);

	void doCustomTasks();

private:

	bool exportH5();
	ubiExportH5FileForm(const ubiExportH5FileForm&);

	ubiExportH5FileForm& operator=(const ubiExportH5FileForm&);

	/// Data members
	SAMGuiCommand         *m_exportH5FileCmd;       
	SAMStringKeyword      *m_OdbNameKw;
	SAMStringKeyword      *m_pathNameKw;     
	SAMFileDialog         *m_fileDB;            

	QString               m_pathString;       
	QStringList           m_patternList;       
	SAMIntTarget          *m_currentPatternTgt; 
	QString               m_readOnlyPattern;   
	uint                  m_Options;       
	QString               m_exportH5FileType;   
};


#endif  // ubiExportH5FileForm_h
