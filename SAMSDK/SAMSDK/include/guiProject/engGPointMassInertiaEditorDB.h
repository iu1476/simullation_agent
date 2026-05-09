#ifndef engGPointMassInertiaEditorDB_h
#define engGPointMassInertiaEditorDB_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: engG_PointMassInertiaEditorDB.h
//
// Description: Dialog box class for the coupling constraint.
//
//

// Includes

// Begin local includes

#include <gfwEditorDB.h>
#include <kefGInertiaContainerProxy.h>
#include <kefCPointMassInertia.h>
#include <rgnGSetProxy.h>
#include <gfwExtendedRefCombo.h>

class SAMRefComboBox; 
class QLabel;
class QGroupBox;
class QFormLayout;
class QHBoxLayout;
class QTabWidget;
class QWidget;
class QRadioButton;
class QLineEdit;
class QCheckBox;
class QMessageBox;

class engGPointMassInertiaEditorDB : public gfwEditorDB
{
	Q_OBJECT

public:
	static engGPointMassInertiaEditorDB *TheInstance(SAMForm *);
	static void Finalize();
private:
	engGPointMassInertiaEditorDB(SAMForm*);
public:
	~engGPointMassInertiaEditorDB();

	void SetDefaultState(const QString&);

	void RetrieveEO(const QString& eo);
	void Populate();
	void DisplayEO();
	void UpdateName();

	bool AreDataChanged() const;
	bool bailout() { return (AreDataChanged()); }
	bool AreDataComplete() const;
	bool CheckValid();

	QString CommandString();

	inline void SetRegionEditedFlag(bool flag) { regionEdited = flag; };
	void SetCsysName(const QString&);        // CSYS name
	void SetCsysEditedFlag(bool); // T = CSYS has been modified
	void SetRegionName();
private:

	void AddControlArea();
	void CommitChanges();
	//Data Members

	bool regionEdited; // T/F = region is/is not edited
	bool csysEdited;    // T/F = CSYS is/is not modified
	//QString csysName;        // CSYS datum name

								// Singleton
	static engGPointMassInertiaEditorDB *theInstance;

	// Proxys (eoProxy is inherited from base class)
	kefGInertiaContainerProxy containerProxy;
	kefGInertiaProxy *inertiaProxy;
	rgnGSetProxy  *setProxy;

	// Components to handle data

	QLabel* nameLabel; 
	QLabel* typeLabel;
	gfwExtendedRefCombo *regionExtendedCb;
	SAMRefComboBox *regionBtn;
	QRadioButton *IsotropicRadio;
	QLineEdit *IsotropicLineEdit;
	QCheckBox *SpecifyCheckBox;
	QLabel *i11_lable, *i22_lable, *i33_lable, *i12_lable, *i13_lable, *i23_lable;
	QLineEdit *i11_lineEdit, *i22_lineEdit, *i33_lineEdit, *i12_lineEdit, *i13_lineEdit, *i23_lineEdit;
	QHBoxLayout *Hlayout0,*Hlayout1,*Hlayout2;
public slots :
	void SpecifyCheckBox_change();
};

inline void
engGPointMassInertiaEditorDB::SetCsysEditedFlag(bool edited)
{
	csysEdited = edited;
}

#endif