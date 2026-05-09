/* -*- mode: c++ -*- */
#ifndef asmGRotateInstanceDB_h
#define asmGRotateInstanceDB_h

// Begin Local Includes
#include <SAMDataDialog.h>
#include <gfwExtendedRefCombo.h>
#include <asmGInstanceReposProxy.h>
#include <SAMListWidget.h>
#include <gfwExtendedListWidget.h>
#include <gfwExtendedListWidget.h>


class QVBoxLayout;
class QHBoxLayout;
class QListWidget;
class QLineEdit;
class QFormLayout;

// Forward declarations
class asmGRotateInstanceForm;
//
// Class definition
//

class asmGRotateInstanceDB : public SAMDataDialog
{
	Q_OBJECT
public:
	/// Constructor.
	asmGRotateInstanceDB(asmGRotateInstanceForm* form);

	/// Destructor.
	~asmGRotateInstanceDB();

private:

	/// Undefined copy constructor (this class has no copy semantics).
	asmGRotateInstanceDB(const asmGRotateInstanceDB&);

	/// Undefined assignment operator (this class has no copy semantics).
	asmGRotateInstanceDB& operator=(const asmGRotateInstanceDB&);

private:
	// Data members
	gfwExtendedListWidget		*instancesExtendedCb;
	SAMListWidget				*inatancesNamesKwd;
	asmGInstanceReposProxy		*instancesProxy;
	QLineEdit                   *startVectorEdit;
	QLineEdit                   *endVectorEdit;
	QLineEdit                   *angleEdit;

private slots:
	void onCmdOk(int) override;
};
#endif  // #ifdef 
