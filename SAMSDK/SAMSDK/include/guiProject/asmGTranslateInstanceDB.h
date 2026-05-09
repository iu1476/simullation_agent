/* -*- mode: c++ -*- */
#ifndef asmGTranslateInstanceDB_h
#define asmGTranslateInstanceDB_h

// Begin Local Includes
#include <SAMDataDialog.h>
#include <gfwExtendedRefCombo.h>
#include <asmGInstanceReposProxy.h>
#include <gfwExtendedListWidget.h>

class QVBoxLayout;
class QHBoxLayout;
class QFormLayout;
class QListWidget;
class QLineEdit;

// Forward declarations
class asmGTranslateInstanceForm;
//
// Class definition
//

class asmGTranslateInstanceDB : public SAMDataDialog
{
	Q_OBJECT
public:
	/// Constructor.
	asmGTranslateInstanceDB(asmGTranslateInstanceForm* form);

	/// Destructor.
	~asmGTranslateInstanceDB();

private:

	/// Undefined copy constructor (this class has no copy semantics).
	asmGTranslateInstanceDB(const asmGTranslateInstanceDB&);

	/// Undefined assignment operator (this class has no copy semantics).
	asmGTranslateInstanceDB& operator=(const asmGTranslateInstanceDB&);

private:
	// Data members
	asmGTranslateInstanceForm   *translateInstanceForm;
	gfwExtendedListWidget		*instancesExtendedCb;
	SAMListWidget				*inatancesNamesKwd;
	asmGInstanceReposProxy		*instancesProxy;
	QLineEdit                   *startVectorEdit;
	QLineEdit                   *endVectorEdit;

private slots:
	void onCmdOk(int) override;
};
#endif  // #ifdef 
