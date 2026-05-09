/* -*- mode: c++ -*- */
#ifndef rgnGRegionListDB_h
#define rgnGRegionListDB_h

// Includes


// Begin local includes
#include <SAMDataDialog.h>
#include <cowListInt.h>
#include <cowListString.h>

// Forward declarations
class SAMTable;
class gfwNameFilterTipDB;
class rgnGRegionListForm;
class QGroupBox;
class QLabel;
class QLineEdit;
class QFormLayout;
class QCheckBox;

// Class definition
class rgnGRegionListDB : public SAMDataDialog
{
	Q_OBJECT
	friend class rgnGRegionListForm;

public:

	// Constructor and destructor:
	rgnGRegionListDB(rgnGRegionListForm* form, bool bVal);
	~rgnGRegionListDB();

	// Method for populating the fields in the control area:
	void Populate();

	void LoadRegionList();

	void GetSelectedRegionNamesAndTypes(cowListString&, cowListInt&);

private:

	// Copy constructor and assignment operator with no definitions:
	rgnGRegionListDB(const rgnGRegionListDB&);
	rgnGRegionListDB& operator=(const rgnGRegionListDB&);

	// Data for region
	void SetRegionData();

	void DisplayThisRegion(const QString&, const QString&);

	// Method for creating the control area of the dialog box:
	void AddControlArea();

	int GetRegionType(int row);
private:

	// Members:
	rgnGRegionListForm* form; // 416, 52 rgnGRegionListForm passed on construct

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
	QCheckBox* highlightBtn; // 456, 57
	QLabel* regionLabel; // 464, 58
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


private slots:
	virtual void onCmdContinue(int) override;
	virtual int onCmdDismiss() override;
	void onHighlightToggled(bool checked);
	void onSelectionChanged();
};

#endif