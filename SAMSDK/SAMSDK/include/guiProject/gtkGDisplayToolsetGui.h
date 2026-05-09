/* -*- mode: c++ -*- */
#ifndef gtkGDisplayToolsetGui_h
#define gtkGDisplayToolsetGui_h

//
// Includes
//

// Begin Local Includes

#include <SQTGAPI.h>
#include <SAMToolsetGui.h>
/*todo
#include <SAMToolbarClient.h>
*/
#include <omiSingleton.h>
#include <omuPrimType.h>
/* todo
#include <gtkGViewOptionsForm.h>
*/
#include <mmgGRemoteModeInstaller.h>
/* todo
#include <gtkGImageRepository.h>
#include <gtkGImageMovieOptForm.h>
*/
//
// Forward Declarations
//

class SAMMenuCommand;
class SAMMenuPane;
class SAMToolButton;
class SAMToolbarGroup;
class gtkGLightOptionsForm;
class gtkGGeneralDisplayOptionsForm;
class gtkGAssemblyDisplayOptionsForm;
class gtkGPartDisplayOptionsForm;
class sesGAssemblyDisplayProxy;
class sesGAssemblyGeomOptionsProxy;
class sesGPartDisplayProxy;
class sesGPartGeomOptionsProxy;
class gfwExplorerFragment;

//
// Class definition
//

/*todo
class gtkGDisplayToolbarClient : public SAMToolbarClient
{
public:

	gtkGDisplayToolbarClient() {}
	~gtkGDisplayToolbarClient() {}

	void update(SAMToolbarGroup* tb, bool isDisabled);
	void addToolbar(SAMToolbarGroup* tb);
	void removeToolbar(SAMToolbarGroup* tb);

private:
};
*/
//
// Class definition
//

class SQTGAPI gtkGDisplayToolsetGui :
	public SAMToolsetGui,
	public omiSingleton<gtkGDisplayToolsetGui>
{
	Q_OBJECT

public slots:

	/* todo
	int onCmdOdbDisplayOptions();
	int onCmdpspOptions();
	int onCmdOverlayPlot();
	int activateImageOptions(bool isMovie);

	int onCmdToggleMesh();
	int onUpdToggleMesh();

	int onCmdToggleReferenceRep();
	int onUpdToggleReferenceRep();
	*/
	void onCmdShowNodes(bool);
	void onCmdShowNodeLabels(bool);

public:

	// Class Interface:
	gtkGDisplayToolsetGui();
	~gtkGDisplayToolsetGui();

	/// Creates the toolset's menu items.
	void createMenuItems(
		QWidget* parent	 ///< Parent Widget.
	);

	/// Creates the toolsets's toolbar items.
	void createToolbarItems();

	/// Activates the toolset. If no mode factory, then this can be empty.
	virtual void activate();
	virtual void deactivate();
	// Method called by module manager to reset display option buttons
	// when swithing modules

	//void resetMenuItems(omuObjectToDisplayTypeEnm);

	///// Provide an accessor to the new form for visible edges.
	//void showEdgeTipDB(void*);
	//void hideEdgeTipDB(void*);

	//void suspendEdgeTipDB();
	//void resumeEdgeTipDB();

	//void setOptionsForm(SAMForm* form);
	//void resetOptionsForm(bool formIsActive);
	///*todo
	//gtkGImageRepository* getImageRepository() const { return imageRepository; }
	//*/
	//void setImgMovOptionsForm(SAMForm* form);
	//void resetImgMovOptionsForm(bool formIsActive);

	//void createImageBranches(const QString& primaryModuleName);

	//void buildToolbarMenu();

	//void addToolbarMenuCommand(SAMToolbarGroup* tb);
	//void removeToolbarMenuCommand(SAMToolbarGroup* tb);
	//void updateToolbarMenuCommand(SAMToolbarGroup* tb, bool isDisabled);

	//void setCustomizeTgtSel(QObject* tgt, uint);

	// Data Members:

private:


	// Copy constructor and operators with no definitions:

	gtkGDisplayToolsetGui(const gtkGDisplayToolsetGui&);
	gtkGDisplayToolsetGui& operator=(const gtkGDisplayToolsetGui&);

	static void contextCB(void* clientPtr, bool dataIsValid);

	/*int togglePartMeshDisplay();
	int toggleAssyMeshDisplay();
	static void assyDisplayCB(void* self, bool ok);
	static void partDisplayCB(void* self, bool ok);

	int togglePartReferenceRepDisplay();
	int toggleAssyReferenceRepDisplay();*/

	// Mode installers for display render style procedures
	mmgGRemoteModeInstaller miWireframe; // 280
	mmgGRemoteModeInstaller miHidden; // 488
	mmgGRemoteModeInstaller miShaded; // 696
	mmgGRemoteModeInstaller miPspOptions; // 904

	// Proxies/options for mesh toggle
	sesGAssemblyDisplayProxy* assyDisplayProxy; // 1112, 139
	sesGPartDisplayProxy* partDisplayProxy; // 1120, 140
	bool assyShowNativeMesh; // 1128
	bool partShowNativeMesh; // 1129

	// Proxies/options for reference rep toggle
	sesGAssemblyGeomOptionsProxy* assyGeomOptionsProxy; // 1136, 142
	sesGPartGeomOptionsProxy* partGeomOptionsProxy; // 1144, 143
	bool assyShowReferenceRep; // 1152
	bool partShowReferenceRep; // 1153

	SAMMenuCommand* layersBtn; // 1160, 145
	SAMMenuCommand* viewerOdbBtn; // 1168, 146
	SAMMenuCommand* dispOptionsBtn; // 1176, 147
	SAMMenuCommand* assyDispOptionsBtn; // 1184, 148
	SAMMenuCommand* pspOptionsBtn; // 1192, 149

	SAMMenuPane* toolbarMenuPane;

	SAMToolButton* wireFrameBtn;
	SAMToolButton* hiddenBtn;
	SAMToolButton* shadedBtn;
	SAMToolButton* meshBtn;

	SAMToolButton* referenceRepBtn;

	SAMToolbarGroup* dispOpGroup;
	SAMToolbarGroup* meshGroup;
	void* plotOptionDialogPtr;
	bool edgeTipSuspended;

	//toolbar actions
	QAction* showPointstAction;
	QAction* PointLabelAction;

	gtkGLightOptionsForm* lightOptionsForm;
	gtkGGeneralDisplayOptionsForm* generalDispOptionsForm;
	gtkGAssemblyDisplayOptionsForm* assemblyDispOptionsForm;
	gtkGPartDisplayOptionsForm* partDispOptionsForm;
	/* todo
	gtkGViewOptionsForm viewOptionsForm;
	SAMMenuCommand* viewOptionsCmd;
	SAMMenuCommand* customizeCmd;
	FXMenuSeparator* customizeSep;

	bool visOptionsFormWasActive;
	SAMMenuCommand* imgMovOptionsCmd;
	bool visImgMovOptionsFormWasActive;
	gtkGImageMovieOptForm* imgMovOptionsForm;

	gtkGImageRepository* imageRepository;
	gfwExplorerFragment* imageFragment;
	gtkGDisplayToolbarClient toolbarClient;
	*/
	QObjectList tbMenuCmdList;
	QObject* customizeTgt;
	uint customizeSel;
};
#endif // #ifdef gtkGDisplayToolsetGui_h