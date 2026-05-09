/* -*- mode: c++ -*- */
#ifndef prtGSolidCuboidDB_h
#define prtGSolidCuboidDB_h

// Begin Local Includes
#include <SAMDataDialog.h>

//QT

#include <QValidator>
#include <QLabel>
#include <QLineEdit>
#include <QGroupBox>

#include <QFormLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>

// Forward declarations
class prtGSolidCuboidForm;
class QLineEdit;
//
// Class definition
//

class prtGSolidCuboidDB : public SAMDataDialog
{
	Q_OBJECT
public:
	/// Constructor.
	prtGSolidCuboidDB(prtGSolidCuboidForm* form);

	/// Destructor.
	~prtGSolidCuboidDB();

private:

	/// Undefined copy constructor (this class has no copy semantics).
	prtGSolidCuboidDB(const prtGSolidCuboidDB&);

	/// Undefined assignment operator (this class has no copy semantics).
	prtGSolidCuboidDB& operator=(const prtGSolidCuboidDB&);

	bool validateInput();
private:
	// Data members
	QLineEdit* lengthEdit;
	QLineEdit* widthEdit;
	QLineEdit* heightEdit;
	QLineEdit* elementSizEdit;

private slots:
	void onCmdOk(int) override;

};
#endif  // #ifdef 
