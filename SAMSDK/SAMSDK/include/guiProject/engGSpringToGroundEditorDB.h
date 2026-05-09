#ifndef engGSpringToGroundEditorDB_h
#define engGSpringToGroundEditorDB_h


#include <gfwEditorDB.h>
#include <kefGSpringContainerProxy.h>
#include <kefGSpringProxy.h>
#include <kefCSpringToGround.h>
#include <rgnGSetProxy.h>
#include <gfwExtendedRefCombo.h>

#include <SAMComboBox.h>
class SAMRefComboBox;
class QLabel;
class QGroupBox;
class QFormLayout;
class QCheckBox;
class QLineEdit;
class QMessageBox;

class engGSpringToGroundEditorDB : public gfwEditorDB
{
	Q_OBJECT

protected:
	engGSpringToGroundEditorDB();

public:
	static engGSpringToGroundEditorDB *TheInstance(SAMForm *);
	static void Finalize();

private:
	engGSpringToGroundEditorDB(SAMForm*);

public:
	~engGSpringToGroundEditorDB();

	void SetDefaultState(const QString& object);

	// These are inherited methods:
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
	void SetRegionSpace(const int rgnSpace) { regionSpace = rgnSpace; }
	void SetTwistDof(const bool twist) { twistDof = twist; }

	/*
	// Callback functions
	static void CsysBtnCB(gut_CsysWidget *, void *);*/

private:
	void AddControlArea();
	void CommitChanges();
	void SetDofValue(const int value);
	int GetDofCommandValue() const;
	void SetAvailableDofs();

	//Data Members
	bool regionEdited; // T/F = region is/is not edited
	bool csysEdited, twistDof;    // T/F = CSYS is/is not modified
	//QString csysName;        // CSYS datum name
	int regionSpace;

	// Singleton
	static engGSpringToGroundEditorDB *theInstance;

	// Proxys (eoProxy is inherited from base class)
	kefGSpringContainerProxy containerProxy;
	kefGSpringProxy *springProxy;
	rgnGSetProxy  *setProxy;
	// Components to handle data

	QLabel* nameLabel;
	QLabel* typeLabel;
	SAMComboBox *Degreecombox;
	QCheckBox *StiffnessCheckBox;
	QLineEdit *SpringLineEdit;
	gfwExtendedRefCombo *regionExtendedCb;
	SAMRefComboBox *regionBtn;
public slots :
	void StiffnessCheckBox_change();
};

inline void engGSpringToGroundEditorDB::SetCsysEditedFlag(bool edited)
{
	csysEdited = edited;
}

#endif