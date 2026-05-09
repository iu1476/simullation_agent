/* -*- mode: c++ -*- */
#ifndef mgnGMeshRebulidDB_h
#define mgnGMeshRebulidDB_h

// Begin Local Includes
#include <SAMDataDialog.h>
#include <rgnGSetProxy.h>
#include <gfwExtendedRefCombo.h>
// Forward declarations

class mgnGMeshRebulidForm;

class SAMRefComboBox;
class QLineEdit;
class QFormLayout;
class QVBoxLayout;
class QGroupBox;
class QMessageBox;

//
// Class definition
//

class mgnGMeshRebulidDB : public SAMDataDialog
{
	Q_OBJECT
public:
	/// Constructor.
	mgnGMeshRebulidDB(mgnGMeshRebulidForm* form);

	/// Destructor.
	~mgnGMeshRebulidDB();

private:

	/// Undefined copy constructor (this class has no copy semantics).
	mgnGMeshRebulidDB(const mgnGMeshRebulidDB&);

	/// Undefined assignment operator (this class has no copy semantics).
	mgnGMeshRebulidDB& operator=(const mgnGMeshRebulidDB&);

private:
	rgnGSetProxy* setProxy;
	// Data members
	gfwExtendedRefCombo *regionExtendedCb;
	SAMRefComboBox *regionNames;
	QLineEdit* MeshSizeEdit;
	QLineEdit* widthEdit;
	QLineEdit* elementNumberAlongXEdit;
	QLineEdit* elementNumberAlongYEdit;

};
#endif  // #ifdef 
