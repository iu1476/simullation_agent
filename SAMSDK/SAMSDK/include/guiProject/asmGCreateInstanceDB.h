/* -*- mode: c++ -*- */
#ifndef asmGCreateInstanceDB_h
#define asmGCreateInstanceDB_h

// Begin Local Includes
#include <SAMDataDialog.h>
#include <gfwExtendedRefCombo.h>
#include <gfwPartReposProxy.h>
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
class asmGCreateInstanceForm;
//
// Class definition
//

class asmGCreateInstanceDB : public SAMDataDialog
{
	Q_OBJECT
public:
	/// Constructor.
	asmGCreateInstanceDB(asmGCreateInstanceForm* form);

	/// Destructor.
	~asmGCreateInstanceDB();

private:

	/// Undefined copy constructor (this class has no copy semantics).
	asmGCreateInstanceDB(const asmGCreateInstanceDB&);

	/// Undefined assignment operator (this class has no copy semantics).
	asmGCreateInstanceDB& operator=(const asmGCreateInstanceDB&);

private:
	// Data members
	gfwExtendedListWidget		*partsExtendedCb;
	SAMListWidget				*partsNamesKwd;
	gfwPartReposProxy			*partsProxy;
};
#endif  // #ifdef 
