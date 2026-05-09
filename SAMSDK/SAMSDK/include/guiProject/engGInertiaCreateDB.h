#ifndef engGInertiaCreateDB_h
#define engGInertiaCreateDB_h


// Begin local includes

#include <gfwCreateDB.h>
#include <typTypeTag.h>

//
// Forward declarations
//

class SAMList;
class QString;
class engGInertiaCreateForm;
class QFormLayout;
class QHBoxLayout;
class QVBoxLayout;
class QLabel;
class QListWidget;


//
// Class definition
//

class engGInertiaCreateDB : public gfwCreateDB
{
	// Class Interface:
	Q_OBJECT

protected:
	engGInertiaCreateDB();


public:

	engGInertiaCreateDB(engGInertiaCreateForm *, QObject* nameTgt);
	~engGInertiaCreateDB();

	void GetCreateData(QString &name, int &ctgory, typTypeTag &type);
	void SetCategory(int category);
	void CreateTypesList(int category, QWidget * parent);

private:

	// Copy constructor and assignment operator with no definitions:
	engGInertiaCreateDB(const engGInertiaCreateDB &);
	engGInertiaCreateDB & operator=(const engGInertiaCreateDB &);

	void AddToControlArea();

	// Data Members:
private:

	int                         category;
	int                         type;
	// GUI Data Components
	QListWidget *MechanicalList;
	//SAMList *engineeringFeatureTypes;
};

#endif  // #ifdef engG_InertiaCreateDB_h
