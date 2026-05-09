/* -*- mode: c++ -*- */
#ifndef edtGCornerBracketForm_h
#define edtGCornerBracketForm_h
#include <mmgGRemoteModeInstaller.h>
#include <SAMProcedureForm.h>

// Forward declarations
class SAMDialog;
class gfwRepository;
class edtKHCProc;

//
// Class definition
//
class edtGCornerBracketDB;
class edtGCornerBracketForm : public SAMProcedureForm

{
	Q_OBJECT	
public:

	// Constructor and destructor:
	edtGCornerBracketForm(SAMGuiObjectManager* owner);
	~edtGCornerBracketForm();

	virtual void packageUserData(const QString& cmd);

	void Reset(const omuPrimTuple&);

	omuPrimTuple InitValues() const { return initValues; }

protected:

	// Copy constructor and operators with no definitions:
	/*edtGCornerBracketForm(const edtGCornerBracketForm&);
	edtGCornerBracketForm& operator=(const edtGCornerBracketForm&);*/

	/// Returns the first dialog to be posted.
	virtual SAMDialog* getFirstDialog();

	edtGCornerBracketDB* createDB; // 624, 78
	omuPrimTuple initValues;  // 632 dialog box initial data
};
#endif