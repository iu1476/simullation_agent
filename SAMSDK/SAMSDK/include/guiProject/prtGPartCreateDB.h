/* -*- mode: c++ -*- */
#ifndef prtGPartCreateDB_h
#define prtGPartCreateDB_h

// Begin Local Includes
#include <SAMDataDialog.h>
#include <cowListInt.h>

// Forward declarations
class QLineEdit;
class prtGPartCreateForm;
class SAMNameValidator;
//
// Class definition
//

class prtGPartCreateDB : public SAMDataDialog
{
    Q_OBJECT

public:
    // Constructor and destructor:
    prtGPartCreateDB(prtGPartCreateForm* frm, QObject *nameTgt);
    ~prtGPartCreateDB();

    QString getPartName() const;

private:

    // Copy constructor and operators with no definitions:
    prtGPartCreateDB(const prtGPartCreateDB & );
    prtGPartCreateDB& operator=(const prtGPartCreateDB&);
    
    // default part name
    QString DefaultObjectName() const;

	SAMNameValidator* text; // 416, 52

    prtGPartCreateForm *form; // 776, 98private slots:

private slots:
	void onCmdOk(int) override;

};
#endif  // #ifdef prtG_PartCreateDB_h
