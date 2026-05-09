/* -*- mode: c++ -*- */
#ifndef visGFrameDB_h
#define visGFrameDB_h
//
// Begin local includes
//
#include <SAMDataDialog.h>
#include <SAMColumnItems.h>
#include <odiCStepFrameDesc.h>
/*
#include <visGStepFrameSelection.h>
#include <anmGSessionProxy.h>
*/
//
// Forward declarations
//
class  AFXTable;
class  FXButton;
class  visGFrameForm;


//
// Class definition
//

class visGFrameDB : public SAMDataDialog
{
    friend class visGFrameForm;
    Q_OBJECT
public:
    visGFrameDB(visGFrameForm* form);
    ~visGFrameDB();
    /*
public slots:
    /// Message handlers for item providers
    void onCmdGetStringValue();
    void onCmdGetVersion();

    /// Message handlers to pass on widget processing to keywords.
    void onCmdFrameSelected();
    void onCmdFramePass();
    void onCmdStepSelected();
    void onCmdStepPass();
    void onDoubleClick();

    */
private:
    visGFrameForm* frameForm;	///< Form pointer provided upon construction.
    ///  Items used for tables and list widgets
    QString frameItems;	///< Items provided to primary table.     
    QString stepItems;	///< Items provided to primary table.     

    /// Version numbers which are imcremented when items change values
    uint frameVersion;	///< Version # for primary items.
    uint stepVersion;	///< Version # for primary items.

    /// Widgets used in the different panels
    AFXTable* frameTable;	///< Table that list frame info.
    AFXTable* stepTable;	///< Table with the step info
    FXButton* fieldBtn;      	///< Button to launch the visGVariable form.

    /// Action area button pointers used for stippling.
    FXButton* okBtn;
    FXButton* applyBtn;
    FXButton* varBtn;

    /// Data attached to string keyword for frame table.
    SAMColumnItems     selectedFrameItems;
    SAMColumnItems     selectedStepItems;

    /// Callbacks called when odb changes.
    static void odbStepCB(void* udata, bool val);
    static void userStepCB(void* udata, bool val);
    static void anmEndCB(void* udata, bool val);
    bool inOdbCB;

    void onOdbStepChanged();

    /* todo
    visGStepFrameSelection stepFrameSelect;
    */

    void filterFrames(int stepIndex, int frameIndex, bool userStep, const QString&);
    QString getUserStepCommand();

    /*
    anmGSessionProxy anmProxy;
    */
    odiCStepFrameDescList stepList;
    odiCStepFrameDescList userStepList;

    bool userStepSelected();
};

#endif   // #ifdef visGFrameDB_h