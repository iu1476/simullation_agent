#ifndef engGSpringCreateDB_h
#define engGSpringCreateDB_h


// File Name: engG_SpringCreateDB.h
// Description:
//    This class, derived from the gfw_CreateDB class, is designed for the
//    Create Spring dialog box of the Interaction module GUI.

// Includes
// Begin local includes
#include <gfwCreateDB.h>
#include <typTypeTag.h>

// Forward declarations
class SAMList;
class QString;
class engGSpringCreateForm;
class QListWidget;

class engGSpringCreateDB : public gfwCreateDB
{
	Q_OBJECT

protected:
	engGSpringCreateDB();

public:
	engGSpringCreateDB(engGSpringCreateForm *, QObject *nameTgt);
	~engGSpringCreateDB();

	void GetCreateData(QString &name, int &ctgory, typTypeTag &type);
	void SetCategory(int category);
	void CreateTypesList(int category, QWidget * parent);

private:
// Copy constructor and assignment operator with no definitions:
	engGSpringCreateDB(const engGSpringCreateDB &);
	engGSpringCreateDB & operator=(const engGSpringCreateDB &);

	void AddToControlArea();

// Data Members:
private:
	int category, type;

	//FXWindow *currentLabel, *procNameLabel;

	// GUI Data Components
	SAMList *engineeringFeatureTypes;
	QListWidget *MechanicalList;

};

#endif  // #ifdef engG_SpringCreateDB_h