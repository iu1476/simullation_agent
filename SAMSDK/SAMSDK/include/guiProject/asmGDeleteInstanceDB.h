/* -*- mode: c++ -*- */
#ifndef asmGDeleteInstanceDB_h
#define asmGDeleteInstanceDB_h

// Begin Local Includes
#include <SAMDataDialog.h>
#include <gfwExtendedRefCombo.h>
#include <asmGInstanceReposProxy.h>
#include <gfwInstancePartProxy.h>
#include <SAMListWidget.h>
#include <gfwExtendedListWidget.h>

#include <omuPrimTuple.h>
#include <SAMStringKeyword.h>
#include <QListWidget>
#include <gfwExtendedListWidget.h>


class QVBoxLayout;
class QGridLayout;
class QListWidget;

// Forward declarations
class asmGDeleteInstanceForm;
//
// Class definition
//

class asmGDeleteInstanceDB : public SAMDataDialog
{
	Q_OBJECT
public:
	/// Constructor.
	asmGDeleteInstanceDB(asmGDeleteInstanceForm* form);

	/// Destructor.
	~asmGDeleteInstanceDB();

private:

	/// Undefined copy constructor (this class has no copy semantics).
	asmGDeleteInstanceDB(const asmGDeleteInstanceDB&);

	/// Undefined assignment operator (this class has no copy semantics).
	asmGDeleteInstanceDB& operator=(const asmGDeleteInstanceDB&);

	void onCmdOk(int) override;
private:
	// Data members
	gfwExtendedListWidget			*instancesExtendedCb;
	SAMListWidget					*instancesNamesKwd;
	asmGInstanceReposProxy			*instancesProxy;
	gfwInstancePartProxy            *instancePartProxy;
};
#endif  // #ifdef 
