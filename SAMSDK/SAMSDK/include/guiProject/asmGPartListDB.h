/* -*- mode: c++ -*- */
#ifndef asmGPartListDB_h
#define asmGPartListDB_h

//
// Includes
//

// Begin local includes
#include <cowListString.h>
#include <modGQCDialog.h>
#include <SAMDataDialog.h>

//
// Forward declarations
class SAMListWidget;
class asmGPartListForm;
class SAMIntTarget;
class omuPrimTuple;
class QCheckButton;
class QRadioButton;
class QGroupBox;
class QLabel;

//
// Data
//
struct asmGItemListData
{
    int numItems;
    cowListString itemNames;
};

//
// Class definition
//

class asmGPartListDB : public modGQCDialog
{
    Q_OBJECT

public:
    virtual int okBtnPressed();
    virtual int applyBtnPressed();
    virtual int cancelBtnPressed();

public slots:
    int onCmdDoubleClick(QObject*, uint, void*);
    void onCmdPartList();

public:
    // Constructor and destructor:
    asmGPartListDB(asmGPartListForm* form);
    ~asmGPartListDB();
    
    const cowListString& SelectedPartNames() const { return selPartNames; }
    const cowListString& SelectedModelNames() const { return selModelNames; }
    int GetInstanceType() const;

    void SetData(omuPrimTuple);

    virtual void Populate();
    bool AutoOffset()const;
private:

    // Copy constructor and operators with no definitions:
    asmGPartListDB(const asmGPartListDB&);
    asmGPartListDB& operator=(const asmGPartListDB&);
    int operator==(const asmGPartListDB&) const;
    int operator!=(const asmGPartListDB&) const;

    // Data for part
    asmGItemListData* part_data; // 424, 53
    asmGItemListData* model_data; // 432, 54

    // Method for creating the control area of the dialog box:

    void AddControlArea();

    // Members:
    SAMListWidget* partList; // 440, 55
    SAMListWidget* modelList; // 448, 56
    int* partMesh; // 456, 57
    QCheckButton* offsetBtn; // 464, 58
    QRadioButton* lightweightBtn;
    QRadioButton* heavyweightBtn;
    /*
    FXSwitcher* switcher;
    */
    SAMIntTarget* typeTgt; // 496, 62

    cowListString selPartNames; // 504
    cowListString selModelNames; // 536

    asmGPartListForm* partListForm; // 568, 71
};


#endif  // #ifdef asmGPartListDB_h