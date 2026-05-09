/* -*- mode: c++ -*- */
#ifndef ftsGFeatListDB_h
#define ftsGFeatListDB_h


// Begin local includes
#include <modGQCDialog.h>
#include <cowListInt.h>
#include <cowListString.h>

//
// Forward declarations
//
class SAMTable;
class QGroupBox;
class ftsGFeatListForm;
class gtkGFeatListProxy;
class omuPrimTuple;

//
// Data
//
struct ftsGFeatListData
{
    int noteID;
    int numFeatures;
    cowListInt ids;
    cowListInt status;
    cowListInt stipple;
    cowListInt numChildren;
    int** childIds; // child or parent id array
    cowListString featNames;
    int ownerType;
    QString partName;
};


// Class definition
class ftsGFeatListDB : public modGQCDialog
{
    Q_OBJECT

public slots:
    /*
    int SelectCB(FXObject*, FXSelector, void*);
    int DeselectCB(FXObject*, FXSelector, void*);
    int OKBtnCB(FXObject*, FXSelector, void*);
    */

public:
    int okBtnPressed();
    int cancelBtnPressed();

public:
    // Constructor and destructor:
    ftsGFeatListDB(ftsGFeatListForm*);
    ~ftsGFeatListDB();

    // Method for populating the fields in the control area:
    void Populate();

    const cowListInt& FeatIDs() const { return selectedFeatureIds; }
    int NoteID() const { return feat_data->noteID; }

    void SetFeatureData(omuPrimTuple);

private:
    // Copy constructor and operators with no definitions:
    ftsGFeatListDB(const ftsGFeatListDB&);
    ftsGFeatListDB& operator=(const ftsGFeatListDB&);

    // Data for Feature
    ftsGFeatListData* feat_data; // 424, 53

    // Method for creating the control area of the dialog box:
    void AddControlArea();
    void LoadFeatureList();

    void show();
    void hide();

    int GetFeatureIndexFromId(int);

    // Members:

    QGroupBox* featureFrame; // 432, 54
    SAMTable* featureGrid; // 440, 55
    cowListInt userFeatureIds; // 448, ids selected by user
    cowListInt selectedFeatureIds; // 480 ids selected by user + children
    bool isOkFromKey; // 512

    // Needed to issue 'highlight command'
    static void QueryCB(void* clientData, bool isValid);

    QString GetStatusString(int) const;


    // ftsGFeatListForm passed on construct
    ftsGFeatListForm* form; // 520, 65
    cowListInt hilited_feat_num; // 528
    gtkGFeatListProxy* featProxy; // 560, 70
    bool registeredQuery; // 568
    int triggerCount; // 572, 143

    bool multipleSelect; // 576

    QColor stippleColor;
    QColor regularColor;
};

#endif  // #ifdef ftsGFeatListDB_h
