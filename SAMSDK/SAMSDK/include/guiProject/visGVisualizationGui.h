/* -*- mode: c++ -*- */
#ifndef visGVisualizationGui_h
#define visGVisualizationGui_h

#include <SAMModuleGui.h>

#include <mmgGRemoteModeInstaller.h>
#include <omuPrimType.h>
#include <omuPrimStrDictionary.h>

#include <sesGCurrentViewProxy.h>
#include <odiCCategoryDesc.h>

class QToolButton;
class SAMMenu;
class visGContourOptionsForm;
class visGOrientOptionsForm;
class visGSelectPlotModeDB;
class visGSymbolOptionsForm;
class visGDeformedOptionsForm;
class visGUndeformedOptionsForm;
class visGXYFromFieldForm;
class visGXYThicknessForm;
class visGFieldVariablesSctPtForm;
class visGFieldReportForm;
class visGFreeBodyReportForm;
class visGDisplayBodyOptionsForm;
class odpGOdbDisplayForm;
class odpGVisViewOptionsForm;
class visGStressLineForm;
class visGCutOptionsForm;
class visGFreeBodyOptionsForm;
class anmGPlayImageFileForm;
class anmGSaveAnmForm;
class visGAnimToolbarForm;
class visGActiveStepFrameForm;
class visGSetContourDivisionsForm;

class visGFrameForm;
class visGVariableForm;
class visGSectionPointForm;

class visGOdbExplorerFragment;
class visGStepExplorerFragment;
class visGFrameExplorerFragment;
class gfwExplorerFragment;

class anmGImageMovieOptForm;
class dgtGDMReplyHandler;

class visGVisualizationGui : public SAMModuleGui
{
    Q_OBJECT

public:
    visGVisualizationGui();
    ~visGVisualizationGui();

    // Get sole instantiation of this class
    static visGVisualizationGui* Module();

    // Query callbacks
    static void OdbCB(void* clientData, bool);
    static void CurrentViewProxyCB(void* clientData, bool);
    static void QuikEndCB(void* clientData, void*);

    // Note: This dialog box is popped up from SectionPointDB and VariableDB
    // when a command is to be processed

    void popSelectPlotModeDB(QWidget* owner);

    // Shows the field variable section point selector.
    void setFieldVariableSctPtDB(
        const odiCCategoryDescMap& descMap,
        QObject* target,       // On commit target
        QByteArray msg              // On commit message
    );

    void activateFieldVariableSctPtDB();

    visGVariableForm* getVariableForm() const
    {
        return variableForm;
    }

    visGSetContourDivisionsForm* getContourDivisionsForm() const
    {
        return contourDivisionsForm;
    }

    odpGOdbDisplayForm* getOdbDisplayForm() const
    {
        return odbDisplayOptionsForm;
    }
    /*
    void onCmdStepActivate();
    void onCmdActiveFramesActivate();
    void onCmdFieldActivate();

    void onCmdFramesActive();
    void onCmdFramesInactive();
    void onCmdFrameActive();
    void onCmdFrameInactive();

    void onCmdInstReplace();
    void onCmdInstAdd();
    void onCmdInstRemove();
    void onCmdInstIntersect();
    void onCmdInstEither();

    void onCmdMatReplace();
    void onCmdMatAdd();
    void onCmdMatRemove();
    void onCmdMatIntersect();
    void onCmdMatEither();

    void onCmdSectReplace();
    void onCmdSectAdd();
    void onCmdSectRemove();
    void onCmdSectIntersect();
    void onCmdSectEither();

    void onCmdElemSetReplace();
    void onCmdElemSetAdd();
    void onCmdElemSetRemove();
    void onCmdElemSetIntersect();
    void onCmdElemSetEither();

    void onCmdNodeSetReplace();
    void onCmdNodeSetAdd();
    void onCmdNodeSetRemove();
    void onCmdNodeSetIntersect();
    void onCmdNodeSetEither();

    void onCmdSurfSetReplace();
    void onCmdSurfSetAdd();
    void onCmdSurfSetRemove();
    void onCmdSurfSetIntersect();
    void onCmdSurfSetEither();

    int onUpdNaviFrame();
    void onCmdNavigation();
    void onCmdFrameSelector();
    void onCmdAnimPlayPause();
    int onUpdAnimPlayPause();

    void onCmdMovingCamera();
    void onCmdMovingCameraReset();

    void onCmdPlyStackOptions();
    void onUpdPlyStackOptions();
    */

    void updateButtons();
    
    /*
    virtual void i_addIconsToShortcuts();
    */

protected:
    /// Activates modes when switching into derived module.
    virtual void activate();

    /// Deactivates modes when switching out of derived module.
    virtual void deactivate();

    uint getTypesToDisplay() const;

private:
    void createBranches();
    void createAssyBranches();
    void createUserDataBranches();

    visGVariableForm* variableForm;

    // Methods for initializing all module GUI actions and for creating data
    // for the module GUI in various components:

    void createContextBarItems();

    /// Creates the module's menu items.
    void createMenuItems();

    mmgGRemoteModeInstaller miPan; // 392
    mmgGRemoteModeInstaller miQuikCamera; // 600
    mmgGRemoteModeInstaller miUpdateMDBNode; // 808

    bool registeredQueries; // 1016
    omuPrimStrDictionary lastType; // 1024

    sesGCurrentViewProxy currentViewProxy; // 1112

    // Static member:
    static visGVisualizationGui* theModule;  // the sole object of this class

    // Copy constructor and default operator with no definitions:
    visGVisualizationGui(const visGVisualizationGui&);
    visGVisualizationGui& operator= (const visGVisualizationGui&);

    SAMMenu* resultPane; // 1552, 194
    SAMMenu* plotPane;  // 1560, 195
    SAMMenu* deformedPane;  // 1568, 196
    SAMMenu* contoursPane;  // 1576, 197
    SAMMenu* symbolsPane; // 1584, 198
    SAMMenu* orientPane; // 1592, 199
    SAMMenu* animatePane; // 1600, 200
    SAMMenu* reportPane; // 1608, 201
    SAMMenu* optionsPane; // 1616, 202
    SAMMenu* xyOptionsPane; // 1624, 203

    anmGPlayImageFileForm* playAnmForm; // 1632, 204
    anmGSaveAnmForm* saveAnmForm; // 1640, 205
    visGAnimToolbarForm* animToolbarForm; // 1648, 206
    visGContourOptionsForm* contourOptionsForm; // 1656, 207
    visGDeformedOptionsForm* deformedOptionsForm; // 1664, 208
    visGUndeformedOptionsForm* undeformedOptionsForm; // 1672, 209
    visGOrientOptionsForm* orientOptionsForm; // 1680, 210
    visGSymbolOptionsForm* symbolOptionsForm; // 1688, 211
    visGFrameForm* frameForm; // 1696, 212
    visGSectionPointForm* sectionForm; // 1704, 213
    visGFieldReportForm* fieldReportForm; // 1712, 214
    visGFreeBodyReportForm* freeBodyReportForm; // 1720, 215
    visGXYFromFieldForm* xyFromFieldForm; // 1728, 216
    visGXYThicknessForm* xyThicknessForm; // 1736, 224
    visGFieldVariablesSctPtForm* fieldVariablesSctPtForm;
    visGDisplayBodyOptionsForm* displayBodyOptionsForm;
    odpGOdbDisplayForm* odbDisplayOptionsForm;
    odpGVisViewOptionsForm* odbViewOptionsForm;
    visGStressLineForm* stressLineForm;
    visGCutOptionsForm* cutOptionsForm;
    visGFreeBodyOptionsForm* freeBodyOptionsForm;
    visGActiveStepFrameForm* activeStepFramesForm;
    visGSetContourDivisionsForm* contourDivisionsForm;

    visGOdbExplorerFragment* odbFragment;
    visGStepExplorerFragment* stpFragment;
    visGFrameExplorerFragment* frmFragment;
    gfwExplorerFragment* instFragment;
    gfwExplorerFragment* matFragment;
    gfwExplorerFragment* sctFragment;
    gfwExplorerFragment* histVarFragment;
    gfwExplorerFragment* elemSetsFragment;
    gfwExplorerFragment* nodeSetsFragment;
    gfwExplorerFragment* surfSetsFragment;
    gfwExplorerFragment* usrFragment;

    anmGImageMovieOptForm* imageMovieOptForm;
    dgtGDMReplyHandler* m_replyHandler;

    QToolButton* animateBtn;
    QToolButton* firstBtn;
    QToolButton* prevBtn;
    QToolButton* nextBtn;
    QToolButton* lastBtn;
    SAMMenuCommand* detailPlotOptionCmd;
    mmgGRemoteModeInstaller pspOptionsMI;

};


//
// Inline methods
//

inline visGVisualizationGui*
visGVisualizationGui::Module()
{
    return theModule;
}

#endif  // #ifdef visGVisualizationGui_h