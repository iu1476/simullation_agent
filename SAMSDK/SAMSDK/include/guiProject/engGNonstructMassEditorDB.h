#ifndef engGNonstructMassEditorDB_h
#define engGNonstructMassEditorDB_h


#include <gfwEditorDB.h>
#include <kefGInertiaContainerProxy.h>
#include <kefCNonstructuralMass.h>
#include <rgnGSetProxy.h>
#include <gfwExtendedRefCombo.h>

class SAMRefComboBox;
class QLabel;
class QFormLayout;
class QLineEdit;
class QMessageBox;
class SAMComboBox;
class SAMTextField;
class omuArguments;

class engGNonstructMassEditorDB : public gfwEditorDB
{
	Q_OBJECT

public:
	static engGNonstructMassEditorDB *TheInstance(SAMForm *);
	static void Finalize();
private:
	engGNonstructMassEditorDB(SAMForm*);
public:
	~engGNonstructMassEditorDB();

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
	void SetRegionName();
	//void SetRegionData(rgnC_SpaceBits, rgnC_DimBits);

	// Callback functions
	//int onCmdDiagonalBtn( QObject *, FXSelector, void * );
private:

	void AddControlArea();
	void CommitChanges();
	//Data Members

	QString CreateCommandString() const;
	QString EditCommandString() const;
	void PutArgs(omuArguments& args, const SAMTextField* f,
		const QString& key, double origVal) const;
	void SetFloat(SAMTextField* f, double magnitude);
	void GetFloat(const SAMTextField* f, double& magnitude);

	//Data Members

	//rgnC_SpaceBits space;
	//rgnC_DimBits dim;
	bool regionEdited; // T/F = region is/is not edited

	// Singleton
	static engGNonstructMassEditorDB *theInstance;

	// Proxys (eoProxy is inherited from base class)
	kefGInertiaContainerProxy containerProxy;
	kefGInertiaProxy *inertiaProxy;
	rgnGSetProxy  *setProxy;

	// Components to handle data

	QLabel* nameLabel;
	QLabel* typeLabel;
	SAMRefComboBox *regionBtn;
	SAMComboBox   *unitsMenu;
	QLineEdit     *magnitude;
	SAMComboBox   *distributionMenu;
	gfwExtendedRefCombo *regionExtendedCb;

public slots :
	void units_change(int);
};

#endif