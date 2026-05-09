#ifndef prtGCopyPartFromSetDB_h
#define prtGCopyPartFromSetDB_h


// Begin local includes

#include <gfwCreateDB.h>
#include <typTypeTag.h>
#include <SAMFileDialog.h>
#include <gfwPartReposProxy.h>
#include <rgnGSetProxy.h>
//
// Forward declarations
//



//
// Class definition
//
class prtGCopyPartFromSetForm;
class QComboBox;

class prtGCopyPartFromSetDB : public SAMDataDialog
{
	// Class Interface:
	Q_OBJECT

protected:
	prtGCopyPartFromSetDB();


public:

	prtGCopyPartFromSetDB(prtGCopyPartFromSetForm *);
	~prtGCopyPartFromSetDB();


private:

	// Copy constructor and assignment operator with no definitions:
	prtGCopyPartFromSetDB(const prtGCopyPartFromSetDB &);
	prtGCopyPartFromSetDB & operator=(const prtGCopyPartFromSetDB &);

	void AddToControlArea();

	gfwPartReposProxy *partProxy;
	rgnGSetProxy *setProxy;

	QComboBox* comboSourcePart;
	QComboBox* comboSourceSet;



public slots:
	void onCmdOk(int) override;
	void onSourcePartChanged();

};

#endif  // #ifdef engGInertiaMassTuningDB_h
