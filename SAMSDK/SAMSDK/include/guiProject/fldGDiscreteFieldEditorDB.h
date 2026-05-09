/* -*- mode: c++ -*- */
#ifndef fldGDiscreteFieldEditorDB_h
#define fldGDiscreteFieldEditorDB_h

#include <gfwEditorDB.h>
#include <kfdGDiscreteFieldProxy.h>
#include <kfdGDiscreteFieldContProxy.h>

class kfdCDiscreteField;
template <class T> class qryGWrapperProxy;
typedef qryGWrapperProxy<kfdCDiscreteField> kfdGDiscreteFieldProxy;

class QVBoxLayout;
class QLabel;
class QLineEdit;
class QFormLayout;
class QGroupBox;
class QTableWidget;
class QMenu;
class QMessageBox;
class QRadioButton;
class SAMPrimitiveTable;
class clsxp1DArrayListDouble;
class kfdCDataTable;
//
// Class definition
//

class fldGDiscreteFieldEditorDB : public gfwEditorDB
{
	Q_OBJECT

protected:
	fldGDiscreteFieldEditorDB();

public:

	// Destructor:
	~fldGDiscreteFieldEditorDB();
	static fldGDiscreteFieldEditorDB* TheInstance(SAMForm*);

	static void Finalize();
	void SetDefaultState(const QString &name);
	void RetrieveEO(const QString &name);
	void DisplayEO();
	bool AreDataChanged() const;
	bool CheckValid();
	QString CommandString();
	QString GetCurrentName();

	omuPrimTuple GetDedaultValue(QTableWidget *tableWidget);
	omuPrimTuple GetFieldValue(QTableWidget *tableWidget);


public:

	// Constructor:
	fldGDiscreteFieldEditorDB(SAMForm *form);
	// Copy constructor and assignment operator with no definitions:

	fldGDiscreteFieldEditorDB(const fldGDiscreteFieldEditorDB &);
	fldGDiscreteFieldEditorDB & operator=(const fldGDiscreteFieldEditorDB &);

private:
	static fldGDiscreteFieldEditorDB *theInstance;
	void AddControlArea();
	void UpdateName();
	bool DefatableisEdit(QTableWidget *tableWidget, clsxp1DArrayListDouble defaultDatas);
	bool FieldtableisEdit(QTableWidget *tableWidget, kfdCDataTable fieldDatas);


	kfdGDiscreteFieldContProxy containerProxy;
	kfdGDiscreteFieldProxy	       *discreteFieldProxy;
protected:
	QLineEdit *nameTxt;
	QLineEdit* DescriptionLineEdit;

	QRadioButton* ERadioButton, *NRadioButton, *SRadioButton, *VRadioButton;
	QButtonGroup* LocationButtomGroup, *fieldTypeButtomGroup;
	QStringList EDefaValues, EScalarValues, NScalarValues, NDefaValues;
	QTableWidget *Defatable, *Fieldtable;

	bool DefaultTableisCreate;


public slots:
	void Data_Type_change();
	void tableContextMenuRequested(QPoint pos);
	void onCmdOk(int) override;

};

#endif  
