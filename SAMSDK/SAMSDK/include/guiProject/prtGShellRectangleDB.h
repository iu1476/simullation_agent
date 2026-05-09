/* -*- mode: c++ -*- */
#ifndef prtGShellRectangleDB_h
#define prtGShellRectangleDB_h

// Begin Local Includes
#include <SAMDataDialog.h>

// Forward declarations
class prtGShellRectangleForm;
class QLineEdit;
class QGroupBox;
//
// Class definition
//

class prtGShellRectangleDB : public SAMDataDialog
{
	Q_OBJECT
public:
	/// Constructor.
	prtGShellRectangleDB(prtGShellRectangleForm* form);

	/// Destructor.
	~prtGShellRectangleDB();


private:

	/// Undefined copy constructor (this class has no copy semantics).
	prtGShellRectangleDB(const prtGShellRectangleDB&);

	/// Undefined assignment operator (this class has no copy semantics).
	prtGShellRectangleDB& operator=(const prtGShellRectangleDB&);

	bool validateInput();
private:
	// Data members
	QLineEdit* lengthEdit;
	QLineEdit* widthEdit;
	QLineEdit* elementNumberAlongXEdit;
	QLineEdit* elementNumberAlongYEdit;

private slots:
	void onCmdOk(int) override;

};

#endif