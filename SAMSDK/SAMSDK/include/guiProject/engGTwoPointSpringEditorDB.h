#ifndef engGTwoPointSpringEditorDB_h
#define engGTwoPointSpringEditorDB_h


#include <gfwEditorDB.h>
#include <kefGSpringContainerProxy.h>
#include <kefGSpringProxy.h>
#include <kefCTwoPointSpring.h>
#include <rgnGSetProxy.h>
#include <gfwExtendedRefCombo.h>
#include <SAMPrimitiveTable.h>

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
class QTableWidget;
class QMenu;
class QPushButton;
class QMessageBox;

class engGTwoPointSpringEditorDB : public gfwEditorDB
{
	Q_OBJECT

protected:
	engGTwoPointSpringEditorDB();

public:
	static engGTwoPointSpringEditorDB *TheInstance(SAMForm *);
	static void Finalize();
private:
	engGTwoPointSpringEditorDB(SAMForm*);
public:
	~engGTwoPointSpringEditorDB();

	void SetDefaultState(const QString& object);

	// These are inherited methods:
	void RetrieveEO(const QString& eo);
	void Populate();
	void DisplayEO();
	void UpdateName();

	bool AreDataChanged() const;
	bool bailout() { return (AreDataChanged()); }
	bool CheckValid();

	QString CommandString();

	SAMPrimitiveTable *springstable;

private:
	void AddControlArea();
	//Data Members
	bool regionEdited;  // T/F = CSYS is/is not modified
	//bool csysEdited, twistDof;
	//QString csysName;        // CSYS datum name
	//int regionSpace;

	// Singleton
	static engGTwoPointSpringEditorDB *theInstance;

	// Proxys (eoProxy is inherited from base class)
	kefGSpringContainerProxy containerProxy;
	kefGSpringProxy *springProxy;
	// Components to handle data
	// Components to handle data
	QLabel* nameLabel;
	QLabel* typeLabel;
	QCheckBox *StiffnessCheckBox;
	QLineEdit *SpringLineEdit;
	SAMRefComboBox *regionBtn;

public slots :
	void StiffnessCheckBox_change();
	void springstableContextMenuRequested(QPoint pos);
	void table_click(int row,int column);
	void onCmdOk(int) override;
};

class TableSelectDialog : public SAMDialog
{
	Q_OBJECT
public:
	TableSelectDialog();
	~TableSelectDialog();
	QString Selectset;
private:
	rgnGSetProxy  *setProxy;
	gfwExtendedRefCombo *regionExtendedCb;
	QTableWidget *SetTable;

private slots:
	void accept();
	void cancel();

};
#endif