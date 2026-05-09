/* -*- mode: c++ -*- */
#ifndef rgnGRegionImportFromSessionForm_h
#define rgnGRegionImportFromSessionForm_h

// Begin local includes
#include <SAMForm.h>

class SAMFileDialog;
class SAMGuiCommand;
class SAMStringKeyword;
class gfwPartReposProxy;


class rgnGRegionImportFromSessionForm : public SAMForm
{

	Q_OBJECT

public:

	/// Constructor.
	rgnGRegionImportFromSessionForm(
		SAMGuiObjectManager *owner,     // Owner widget
		uint opts = 0                 // Filtering options.
	);

	/// Destructor.
	~rgnGRegionImportFromSessionForm();

	/// exports the current model file.
	void exportInpFile(const QString &name);

protected:
	/// Constructs the associated dialog.
	SAMDialog * getFirstDialog();

	/// Sends commands and checks whether they completed successfully.
	/// If not, posts a dialog with an error message.
	bool issueCommands(bool writeToReplay = true, bool writeToJournal = false);

	/// Configure keywords.

	// Returns true if we are going to export an inp file.
	bool ImportSecFile(const QString& fileName);

	// Updates the MRU file list in the file toolset.
	void doCustomTasks();

private:

	/// Undefined copy constructor (this class has no copy semantics).
	rgnGRegionImportFromSessionForm(const rgnGRegionImportFromSessionForm&);

	/// Undefined assignment operator (this class has no copy semantics).
	rgnGRegionImportFromSessionForm& operator=(const rgnGRegionImportFromSessionForm&);

	/// Data members
	SAMGuiCommand         *ImportSesFileCmd;
	SAMStringKeyword      *pathNameKw;    
	SAMFileDialog         *m_fileDB;            

	QString               pathString;        
	QStringList           m_patternList;      

	gfwPartReposProxy *partsProxy;
};


#endif  
