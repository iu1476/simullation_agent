/* -*- mode: c++ -*- */
#ifndef rgnGRegionViewDB_h
#define rgnGRegionViewDB_h

// Includes


// Begin local includes
#include <SAMDataDialog.h>
#include <cowListInt.h>
#include <cowListString.h>
#include <QTableWidgetItem>
#include <omuPrimType.h>

// Forward declarations
class SAMTable;
class gfwNameFilterTipDB;
class rgnGRegionViewForm;
class QGroupBox;
class QLabel;
class QLineEdit;
class QFormLayout;
class QCheckBox;

// Class definition
class rgnGRegionViewDB : public SAMDataDialog
{
private:
	friend class rgnGRegionViewForm;
	Q_OBJECT

public slots:
	/*todo
	int BrowserSelectionCB(FXObject*, FXSelector, void*);
	int CancelBtnCB(FXObject*, FXSelector, void*);
	int OKBtnCB(FXObject*, FXSelector, void*);
	*/
public:

	// Constructor and destructor:
	rgnGRegionViewDB(rgnGRegionViewForm* form, bool bVal);
	~rgnGRegionViewDB();

	// Method for populating the fields in the control area:
	void Populate();

	void LoadRegionList();

	void GetSelectedRegionNamesAndTypes(cowListString&, cowListInt&);

	QStringList getLastSelectedSetNames();

private slots:
	void replaceRegions();
	void reMoveRegions();
	void resetMesh();
	void itemSelectionChanged();
	QString generateCommand(const QString& modelName, const QString& partOrInstanceName, QStringList setNames, omuObjectToDisplayTypeEnm dispType);
	
public slots:
	void onCmdCancel(int) override;

private:

	// Copy constructor and assignment operator with no definitions:
	rgnGRegionViewDB(const rgnGRegionViewDB&);
	rgnGRegionViewDB& operator=(const rgnGRegionViewDB&);

	// Data for region
	void SetRegionData();

	void DisplayThisRegion(const QString&, const QString&);

	// Method for creating the control area of the dialog box:
	void AddControlArea();

	int GetRegionType(int row);

private:

	// Members:
	rgnGRegionViewForm* form; // 416, 52 rgnGRegionViewForm passed on construct

	// Table
	SAMTable* regionGrid; // 424, 53

	// Filter text
	QLineEdit* filterText; // 432, 54

	// Filter tip dialog box
	gfwNameFilterTipDB* m_pNameFilterTipDB; // 440, 55

	// These members are used for the titles of the grid displaying
	// the list of regions.
	/*todo
	FXButton* filterTipBtn;
	*/

	QFormLayout* regionFrame; // 472, 59
	QGroupBox* eligibleRgnGb; // 480, 60

	int cellMargin; // 488, 122
	int pick_enum; // 492, 123
	int unhighlight; // 496, 124 0: dont unhighlight on confirm 1: do unhighlight
	int allowNativeMesh; // 500, 125
	bool singleSelect; // 504
	cowListString regionNames; // 512, 128
	cowListString regionTypes; // 544, 136
	cowListString eligibleNames; // 576, 144
	cowListString eligibleTypes; // 608, 152
	cowListInt selectedType; // 640, 160
	cowListString selectedNames; // 672, 168

	QPushButton*    replaceBtn;
	QPushButton*    removeBtn;
	QPushButton*    recoverBtn;

	QList<QString> m_lastSelectedSetNames;

	omuObjectToDisplayTypeEnm lastDispType = omu_NONE;

};

#endif