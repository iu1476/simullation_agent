/* -*- mode: c++ -*- */
#ifndef rgnGSelectSetDB_h
#define rgnGSelectSetDB_h

// Includes


// Begin local includes
#include <SAMDataDialog.h>
#include <cowListInt.h>
#include <cowListString.h>


class SAMTable;
class gfwNameFilterTipDB;
class rgnGSelectSetForm;
class QGroupBox;
class QLabel;
class QFormLayout;
class QCheckBox;

class rgnGSelectSetDB : public SAMDataDialog
{
private:
    friend class rgnGRegionListForm;
    Q_OBJECT


public:

    rgnGSelectSetDB(rgnGSelectSetForm* form, bool bVal);
    ~rgnGSelectSetDB();

    void LoadRegionList();

    void GetSelectedRegionNamesAndTypes(cowListString&, cowListInt&);

	void SetRegionData();


private:
    rgnGSelectSetDB(const rgnGSelectSetDB&);
    rgnGSelectSetDB& operator=(const rgnGSelectSetDB&);


    void DisplayThisRegion(const QString&, const QString&);
    void AddControlArea();
    int GetRegionType(int row);


	void onCmdContinue(int) override;
private:
	rgnGSelectSetForm* form;
    SAMTable* regionGrid; 

    QLabel* regionLabel; 
    QFormLayout* regionFrame; 
    QGroupBox* eligibleRgnGb; 

    int cellMargin; 
    int pick_enum; 
    int allowNativeMesh; 
    bool singleSelect; 
    cowListString regionNames; 
    cowListString regionTypes; 
    cowListString eligibleNames; 
    cowListString eligibleTypes; 
    cowListInt selectedType; 
    cowListString selectedNames; 


};

#endif