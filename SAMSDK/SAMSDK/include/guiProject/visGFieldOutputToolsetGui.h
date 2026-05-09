#ifndef visGFieldOutputToolsetGui_h
#define visGFieldOutputToolsetGui_h

///////////////////////////////////////////////////////////////////////////////
// File Name: visGFieldOutputToolsetGui.h
//
//////////////////////////////////////////////////////////////////////////////// 

// Begin Local Includes
#include <SAMToolsetGui.h>
#include <omiSingleton.h>
#include <odpGOdbDisplayProxy.h>

// Forward declarations
class visGFieldOutputCreateForm;
class visGFieldOutputFromFramesForm;
class odpGPlotStateProxy;
class odpGOdbStepsProxy;
class SAMComboBox;

struct varInfoHolder
{
    int outputPos;
    int invCompEnm;
    QString invCompLbl;
};

// Class definition
class visGFieldOutputToolsetGui : 
    public SAMToolsetGui,
    public omiSingleton<visGFieldOutputToolsetGui>
{
    Q_OBJECT
    friend class omiSingleton<visGFieldOutputToolsetGui>;

public:

    ~visGFieldOutputToolsetGui();

    /// Creates the toolset's menu items.
    void createMenuItems(SAMMenu* parent);

    /// Creates the toolset's toolbox items.
    void createToolboxItems();

    /// Creates the toolset's toolbar items.
    void createToolbarItems();

    // Static method for GUI action callback:
    static void odbDispCB(void* clientData, bool);
    static void plotStateCB(void* clientData, bool);
    static void stepsCB(void* clientData, bool);

public slots:
    void onCmdTgtCombo();
    void onCmdVarCombo();
    void onCmdRefCombo();

    void onCmdPreviousFrame();
    void onCmdNextFrame();

    void onCmdStepChanged(int index);
    void onCmdFrameChanged(int index);
    void onCmdFieldChanged(int index);
    void onCmdComponentChanged(int index);
    void onCmdDisplayTypeChanged(int index);

    void onCmdUpdateOdbInfo(const QString& odbName);
    void onCmdUpdateOdbData();

private:
    visGFieldOutputToolsetGui();

    void updateCombo();

    SAMMenu* m_fieldOutputSubMenu; // 280, 35
    SAMComboBox* m_tgtCombo; // 288, 36
    SAMComboBox* m_foCombo; // 296, 37
    SAMComboBox* m_refCombo; // 304, 38

    SAMComboBox* m_stepComboBox;
    SAMComboBox* m_frameComboBox;
    SAMComboBox* m_fieldComboBox;
    SAMComboBox* m_componentComboBox;
    SAMComboBox* m_displayTypeComboBox;

    visGFieldOutputCreateForm* m_fieldOutputCreateForm; // 312, 39
    visGFieldOutputFromFramesForm* m_createFIfromFramesForm; // 320, 40

    odpGOdbDisplayProxyHandle m_odbDisplayProxy; // 328, 41
    odiCVariableDesc m_curVarDesc; // 336

    int m_numInv; // 592, 148
    int m_symbolMask; // 596, 149
    int m_curTgt; // 600, 150
    unsigned int m_psMask; // 604, 151
    bool m_computePs; // 608
    bool m_processing; // 609

    varInfoHolder* m_holder; // 616, 77
    int m_maxLen;

    odpGPlotStateProxy* m_psProxy;
    odpGOdbStepsProxy* m_stepsProxy;
    QString m_curVpName;
    QString m_prefix;
    QString m_method;
    QString m_psCmd;
    QString m_command;
};

#endif  // #ifdef visGFieldOutputToolsetGui_h