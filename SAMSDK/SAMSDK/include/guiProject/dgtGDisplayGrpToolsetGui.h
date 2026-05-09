/* -*- mode: c++ -*- */
#ifndef dgtGDisplayGrpToolsetGui_h
#define dgtGDisplayGrpToolsetGui_h

//
// Begin Local Includes
//

#include <SVAGMODGAPI.h>

#include <mmgGRemoteModeInstaller.h>

#include <SAMToolsetGui.h>
#include <omiSingleton.h>
//#include <odpCEnums.h>
#include <omuPrimType.h>
#include <omuPrimTuple.h>
#include <cowListInt.h>
#include <cowListString.h>


//
// Forward Declarations
//
class dgtGDisplayGrpModeFactory;
class dgtGDisplayGrpNamesPrtProxy;
class dgtGDisplayGrpNamesAssyProxy;
class dgtGDisplayGrpNamesOdbProxy;
class dgtGDGInstNamesOdbProxy;

class sesGCurrentViewProxy;
class modGModeFactory;

class SAMMenuPane;
class SAMMenuCommand;
class SAMManagerMenuCascade;
class SAMComboBox;

class dgtGDisplayGrpRepository;
class dgtGDisplayGrpInstRepository;

class dgtGDGCreateForm;
class dgtGColorCodeByForm;

class gfwExplorerFragment;

class QWidgetAction;

enum dgtGQuikModeEnm
{
	dgtG_QUIK_MODE_NONE,
	dgtG_QUIK_MODE_REPLACE,
	dgtG_QUIK_MODE_REMOVE,
	dgtG_QUIK_MODE_ALL,
	dgtG_QUIK_MODE_INVERT_DISPLAY,
	dgtG_QUIK_MODE_UNDO,
	dgtG_QUIK_MODE_REDO,
};

//
// Class definition
//

class SVAGMODGAPI dgtGDisplayGrpToolsetGui
	:	public SAMToolsetGui,
		public omiSingleton<dgtGDisplayGrpToolsetGui>
{
	// Friend class:
	friend class visGVisualizationGui;
	friend class omiSingleton<dgtGDisplayGrpToolsetGui>;
	Q_OBJECT

public:
	dgtGDisplayGrpToolsetGui();
	~dgtGDisplayGrpToolsetGui();

	/// Returns a instance.
	static dgtGDisplayGrpToolsetGui* getdgtGDisplayGrpToolsetGui();

	/// Activates the toolset.
	virtual void activate();

	/// Deactivates the toolset.
	virtual void deactivate();

	/// Creates the toolset's menu items.
	void createMenuItems(
		QWidget* parent ///< Parent Widget.
	);

	/// Creates the toolset's toolbar items.
	void createToolbarItems();

	/// Accesses the mode factory
	virtual modGModeFactory* getModeFactory();

	QString GetCurrentDGContainerName() const;

	void SetDefaultColorMode();
	bool ColorModeIsDefault() const;

	void SetCurrentPlotState(int ps) { currentPlotState = ps; }
	int GetCurrentPlotState() const { return currentPlotState; }

	void SetUpDisplayGrpProxy();

	void ResetProxies(omuObjectToDisplayTypeEnm);
	omuObjectToDisplayTypeEnm GetCurrentSetup() const { return currentSetup; }

	dgtGQuikModeEnm GetQuikMode() const { return quikMode; }
	void SetQuikMode(dgtGQuikModeEnm mode) { quikMode = mode; }

	void showNameFilterTipDB(void*);
	void hideNameFilterTipDB(void*);

	dgtGDisplayGrpRepository* Repository();
	dgtGDisplayGrpInstRepository* InstRepository();

	virtual void show(
		uint location ///< Location where GUI components are placed.
	);

	static void ViewportCB(
		void* clientData,
		bool val);

	void CurVpName(QString&) const;

	void setColorCodeState(bool val) { colorCodeState = val; }

	void createBranches(const QString&);

public slots:
	void onCmdSelectItem(int idx);
	void onCmdViewDisplay();

	void showColorCodeToolBar(bool tf);

	/*todo
	int onCmdSelectItem(QObject*, uint, void*);
	int onCmdGlobalTranslucency(QObject*, uint, void*);
	int onUpdGlobalTranslucency(QObject*, uint, void*);
	int onCmdTranslucencyValue(QObject*, uint, void*);
	int onCmdTranslucencyArrow(QObject*, uint, void*);
	*/
public:
	void SetComboItem(int);
	void SetFreeBodyElements(const omuPrimTuple& e) { freeBodyElements = e; }
	const omuPrimTuple& FreeBodyElements() const { return freeBodyElements; }

private:

	int currentPlotState; // 276, 69

	SAMMenuPane* displayGrpPane; // 280, 35
	SAMMenuPane* sliderPane; // 288, 36
	/*todo
	FXArrowButton *arrowBtn; // 296, 37
	*/
	SAMComboBox* colorCombo; // 304, 38
	/*
	SAMSlider *mSlider; // 312, 39
	*/
	SAMToolButton* transpBtn; // 320, 40
	QAction* BeamAction;

	SAMMenuCommand* codeMenu; // 328, 41
	SAMManagerMenuCascade* addCmd; // 336, 42

	dgtGDisplayGrpModeFactory* modeFactory; // 344, 43

	dgtGDisplayGrpNamesPrtProxy* displayGrpPrtProxy; // 352, 44
	dgtGDisplayGrpNamesAssyProxy* displayGrpAssyProxy; // 360, 45
	dgtGDisplayGrpNamesOdbProxy* displayGrpOdbProxy; // 368, 46

	dgtGDGInstNamesOdbProxy* displayGrpInstOdbProxy; // 376, 47

	sesGCurrentViewProxy* curViewProxy; // 384, 48

	void* nameFilterTipPtr; // 392, 49

	mmgGRemoteModeInstaller colorCodeByFI; // 400

	omuObjectToDisplayTypeEnm currentSetup; // 608, 152

	dgtGDisplayGrpRepository* groupRepository; // 616, 77
	dgtGDisplayGrpInstRepository* instRepository; // 624, 78

	mmgGRemoteModeInstaller  rgnSetViewJModeInstaller;

	dgtGDGCreateForm* createForm; // 632, 79
	dgtGColorCodeByForm* colorCodeByForm; // 640, 80

	bool modulesSwitched; // 648
	bool colorCodeState; // 649
	dgtGQuikModeEnm quikMode; // 652, 163

	gfwExplorerFragment* dgFragment; // 656, 82

	void PopulateColors();
	cowListInt colorModes; // 664, 83
	cowListString mapNames; // 696, 87
	omuPrimTuple freeBodyElements; // 729

	QString mcmdPrefix; // 888, 111; 896, 112
	QString mswtKwd; // 904, 113; 912, 114
	QString mvalKwd; // 920, 115; 928, 116
	QString mtrue; // 936, 117; 944, 118
	QString mfalse; // 952, 119; 960, 120

	SAMToolBar* colorCodeToolBar = nullptr;

	QWidgetAction* comboAction;
     
};

#endif // #ifdef dgtGDisplayGrpToolsetGui_h