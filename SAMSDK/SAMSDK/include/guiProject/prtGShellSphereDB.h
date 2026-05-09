/* -*- mode: c++ -*- */
#ifndef prtGShellSphereDB_h
#define prtGShellSphereDB_h

// Begin Local Includes
#include <SAMDataDialog.h>
#include <QVBoxLayout>
#include <QHBoxLayout>

#include <QLabel>
#include <QLineEdit>
#include <QGroupBox>
#include <QTextEdit>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QCheckBox>
// Forward declarations
class prtGShellSphereForm;
class QLineEdit;
//
// Class definition
//

class prtGShellSphereDB : public SAMDataDialog
{
	Q_OBJECT
public:
	/// Constructor.
	prtGShellSphereDB(prtGShellSphereForm* form);

	/// Destructor.
	~prtGShellSphereDB();

private:

	/// Undefined copy constructor (this class has no copy semantics).
	prtGShellSphereDB(const prtGShellSphereDB&);

	/// Undefined assignment operator (this class has no copy semantics).
	prtGShellSphereDB& operator=(const prtGShellSphereDB&);

	bool validateInput();
private:
	// Data members
	QLineEdit*				radiusEdit;
	QSpinBox*				sliceEdit;


private slots:
	void onCmdOk(int) override;

};
#endif  // #ifdef 
