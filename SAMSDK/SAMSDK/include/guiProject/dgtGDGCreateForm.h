/* -*- mode: c++ -*- */
#ifndef dgtGDGCreateForm_h
#define dgtGDGCreateForm_h


// Begin local includes
#include <SAMProcedureForm.h>
#include <dgtGHighlightMode.h>


class dgtGDGCreateDB;
class dgtGDisplayGrpSaveForm;
class SAMStringTarget;



class dgtGDGCreateForm : public SAMProcedureForm, public dgtGHighlightMode
{
    Q_OBJECT

public:
    /// Constructor.
    dgtGDGCreateForm(
        SAMGuiObjectManager *owner      ///< Owner of this form
    );

    /// Destructor.
    ~dgtGDGCreateForm();

    int GetOdbItemIndex() { return odbItemIndex; }
    void SetOdbItemIndex( int idx ) { odbItemIndex = idx; }
    int GetOdbMethodIndex() { return odbMethodIndex; }
    void SetOdbMethodIndex( int idx ) { odbMethodIndex = idx; }
    int GetPartItemIndex() { return partItemIndex; }
    void SetPartItemIndex( int idx ) { partItemIndex = idx; }
    int GetPartMethodIndex() { return partMethodIndex; }
    void SetPartMethodIndex( int idx ) { partMethodIndex = idx; }
    int GetAssyItemIndex() { return assyItemIndex; }
    void SetAssyItemIndex( int idx ) { assyItemIndex = idx; }
    int GetAssyMethodIndex() { return assyMethodIndex; }
    void SetAssyMethodIndex( int idx ) { assyMethodIndex = idx; }
    int GetQuikOdbItemIndex() { return odbQuikItemIndex; }
    void SetQuikOdbItemIndex( int idx ) { odbQuikItemIndex = idx; }
    int GetQuikOdbMethodIndex() { return odbQuikMethodIndex; }
    void SetQuikOdbMethodIndex( int idx ) { odbQuikMethodIndex = idx; }
    int GetQuikPartItemIndex() { return partQuikItemIndex; }
    void SetQuikPartItemIndex( int idx ) { partQuikItemIndex = idx; }
    int GetQuikPartMethodIndex() { return partQuikMethodIndex; }
    void SetQuikPartMethodIndex( int idx ) { partQuikMethodIndex = idx; }
    int GetQuikAssyItemIndex() { return assyQuikItemIndex; }
    void SetQuikAssyItemIndex( int idx ) { assyQuikItemIndex = idx; }
    int GetQuikAssyMethodIndex() { return assyQuikMethodIndex; }
    void SetQuikAssyMethodIndex( int idx ) { assyQuikMethodIndex = idx; }

    bool isEditor();
    SAMStringTarget* getDGNameTarget();

    bool Get_IsMdb() { return isMdb; }
    void Set_IsMdb(bool tf) { isMdb = tf; }

protected:
    SAMDialog* getFirstDialog();

private:

    dgtGDGCreateDB *myDlg; // 632, 77
    int odbItemIndex; // 624, 156
    int odbMethodIndex; // 628, 157
    int partItemIndex; // 632, 158
    int partMethodIndex; // 636, 159
    int assyItemIndex; // 640, 160
    int assyMethodIndex; // 644, 161
    int odbQuikItemIndex; // 648, 162
    int odbQuikMethodIndex; // 652, 163
    int partQuikItemIndex; // 656, 164
    int partQuikMethodIndex; // 660, 165
    int assyQuikItemIndex; // 664, 166
    int assyQuikMethodIndex; // 668, 167
    dgtGDisplayGrpSaveForm *dgSaveAsForm; // 672, 84
    dgtGDisplayGrpSaveForm *dgSaveSelAsForm; // 680, 85
    bool isMdb;
};

#endif  // #ifdef dgtGDGCreateFormh
