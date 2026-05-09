#ifndef SAMBasicMainWindow_h
#define SAMBasicMainWindow_h

#include <SQTIAPI.h>

#include <cowList.h>
#include <cowListString.h>
#include <cowListUint.h>
#include <cowIntTableString.h>
#include <SAMMainWindow.h>
#include <QMainWindow>
#include <QLineEdit>
#include <QStackedWidget>

// Forward declarations
class SAMApp;
class SAMCli;
class SAMForm;
class SAMGuiMode;
class SAMGuiObjectManager;
class SAMToolsetGui;
class SAMTreeTabItem;
class SAMModuleGui;
class SAMProcedureForm;
class SAMPromptArea;
class SAMMenu;
class SAMToolBar;

class QHBoxLayout;
class QVBoxLayout;
class QMenuBar;
class QTabWidget;
class QTextEdit;
class QSplitter;
class QScrollArea;

class SQTIAPI SAMBasicMainWindow : public SAMMainWindow
{
	friend class SAMApp;
	Q_OBJECT
public:
	/// Constructor.
	SAMBasicMainWindow(
		/*QApplication* app,		 ///< FXApp object.*/
		const QString& title, ///< Main window title.
		Qt::WindowFlags flags = Qt::WindowFlags(),	 ///< Main window options.
		int x = 0,		 ///< X location of the main window.
		int y = 0,		 ///< Y location of the main window.
		int w = 0,		 ///< Width of the main window.
		int h = 0,		 ///< Height of the main window.
		QWidget* parent=nullptr
	);

	/// Destructor.
	~SAMBasicMainWindow();

	/// Virtual base class method for creating windowing system resources.
	void create();
	
	/// Registers a module to make it available in the module combo;
	/// also registers the initialization string to be sent to the kernel
	/// the first time the module is loaded.
	void registerModule(
		const QString& displayedName, ///< English Name of the module.
		const QString& moduleName,///< Python module name.
		const QString& kernelInitializationCommand  ///< Python command sent to kernel on module load
	);

	/// Registers a module to make it available in the module combo;
	/// Uses predefined initialization strings for Abaqus modules.
	void registerModule(
		const QString& displayedName, ///< English Name of the module.
		const QString& moduleName ///< Python module name.
	);

	// The following versions of registerModule provide for internationalized string and not provide to customizers.
	// Registers a module and provide an internationalized module string to the module combo
	// also registers the initialization string to be sent to the kernel
	// the first time the module is loaded.
	void registerModule(
		const QString& displayedName,	// English module name
		const QString& i18nName,	// Name appearing in the module combo.
		const QString& moduleName,	// Python module name.
		const QString& kernelInitializationCommand  // Python command sent to kernel on module load
	);

	// Registers a module and provide an internationalized module string to the module combo;
	// Uses predefined initialization strings for Abaqus modules.
	void registerModule(
		const QString& displayedName,	// English module name.
		const QString& i18nName,	// Name appearing in the module combo.
		const QString& moduleName,	// Python module name.
		bool givingTranslation		// Boolean to distinguish register with kernel init command supplied
	);

	/// Returns the displayed name at the given position in the list.
	QString getDisplayedNameAtIndex(int index) const;

	/// Returns the module name for the given displayed name.
	QString getModuleName(const QString& displayedName) const;

	int getNumModules() const;

	// Called by SAMModuleGui in order to create a unique list of all tooselts used by modules.
	void i_registerModuleToolset(
		SAMGuiObjectManager* toolset		//< Pointer to the toolset being registered.
	);

	// Registers the module gui after it is loaded
	void i_registerModuleGui(
		SAMGuiObjectManager* module		//< Pointer to the module being registered.
	);

	void i_setContextBarCB(contextBarCB func)
	{
		m_updateContextBarModuleLists = func;
	}

	void i_updateContextBarModuleLists()
	{
		m_updateContextBarModuleLists();
	}

	/// Returns a pointer to the menubar.
	QMenuBar* getMenubar() const { return menubar; }
	
	/// Returns a pointer to the tools menu pane.
	SAMMenu* getToolMenuPane() const { return toolsMenuPane; }

	// Returns the list of registered modules.
	QObjectList getModules() const { return moduleManagers; }

	/// Returns the module specified by the given name argument.
	SAMModuleGui* getModule(
		const QString& name    ///< A String that specifies the module to get.
	) const;

	/// Returns a pointer to the context bar container.
	QHBoxLayout* getContextBar() const { return contextArea; }

	/// Returns a pointer to the module toolbox container.
	QWidget* getToolbox() const { return toolboxArea; }

	/// Returns a pointer to the prompt area.
	SAMPromptArea* getPromptArea() const { return promptArea; }

	/// Writes a string to the message area.
	void writeToMessageArea(const QString& message);

	/// Set text color of the message area
	void setMessageAreaTextColor(const QColor& color);

	/// Writes a string to the history command area.
	void printPyLog(const QString& command);

	void printSelected(const QString& command);

	// Writes a string to the CLI output area.
	void writeToCliOutput(const QString& message);

	/// Hides the command line interface.
	void hideCli();

	/// Hides the message area interface.
	void hideMessageArea();

	/// Shows the command line interface.
	void showCli();

	/// Shows the message area interface.
	void showMessageArea();

	/// Appends a new tab item to the tree toolset tab book and returns a
	/// vertical frame managed by the new tab item; you must call create()
	/// on the vertical frame after you construct all its child widgets.
	QWidget* appendTreeTab(
		const QString& text,  ///< Text to be shown in the new tab item.
		const QString& name     ///< Name of the new tab item.
	);

	/// Sets the modules that are applicable to the given tree tab. When switching modules,
	/// if the current tab is applicable to the new module, it will remain current. When
	/// a tree tab is created, it is applicable to all modules--use this method to set the
	/// applicability to only certain modules.
	void setApplicabilityForTreeTab(
		const QString& name,        ///< Name of the tab item.
		const QString& moduleNames  ///< A String containing module names separated by commas.
	);

	/// Appends a module name to the list of modules to which a tree tab is applicable.
	void appendApplicableModuleForTreeTab(
		const QString& name,       ///< Name of the tab item.
		const QString& moduleName  ///< Module name to be appended to the list of the tab's applicable modules.
	);

	/// Sets the modules in which a tree tab is visible. When switching modules, if the
	/// tab has not been specified to be visible in the new module, the tab will be hidden;
	/// otherwise it will be shown. When a tree tab is created it is visible in all
	/// modules--use this method to set the visibility to only certain modules.
	void setVisibilityForTreeTab(
		const QString& name,         ///< Name of the tab item.
		const QString& moduleNames   ///< A String containing module names separated by commas.
	);

	/// Appends a module to the list of modules in which a tree tab is visible.
	void appendVisibleModuleForTreeTab(
		const QString& name,       ///< Name of the tab item.
		const QString& moduleName  ///< Module name to be appended to the list of the tab's modules in which it is visible.
	);

	/// Sets the tree toolset tab book's current tab item to the tab item
	/// specified by the given name.
	void setCurrentTreeTab(
		const QString& name   ///< Name of the tab item to be set current.
	);

	/// Returns the current tab item.
	SAMTreeTabItem* getCurrentTreeTab();

	// Sets the current tab and tab visibility based on the current module.
	// Called by the ubi_TreeToolsetGui's onModuleChanged method.
	void setTreeTabsForCurrentModule();

	// Returns a pointer to the container for the drawing area.
	QWidget* i_getCanvas() const { return canvasArea; }

	// Shows or hides the tab book used by the tree toolset.
	void i_showTreeTabBook(
		bool show       // Specify true to show or false to hide the tab book.
	);

	// Returns true if the tab book used by the tree toolset is shown.
	bool i_isTreeTabBookShown() const;

	// Returns a pointer to the CLI area.
	SAMCli* i_getCli() const { return commandArea; }

	// Returns the name of the current procedure or an empty string if none.
	QString i_getCurrentProcedureName() const;

	// Returns the kernel initialization string for the given module.
	// May be empty if already loaded.
	QString i_GetKernelInitializationCommand(const QString& modNm);

	// Returns list of displayed module names used in context bar combo.
	cowListString i_getDisplayedModuleList() const { return displayedModuleList; }

	// Returns list of translated module names used in context bar combo.
	cowListString i_getI18nModuleList() const { return i18nModuleList; }

	///< Displayed module name (English).
	QString i_getI18nName(const QString& displayedName) const;

	void addRightTableWidget(QWidget*, QString name);
	void hideRightColumn();
	void showRightColumn();
	//If the module has a value,it can be used to 
	//control the switching of the current rendering window
	void addCanvasArea(QWidget* qw, QString moduleName = "");
	void setCanvasArea(int indexValue);
	cowIntTableString getCanvasAreaModuleMap() const;

	void setRightQLineEdit(QLineEdit*);

public slots:
	void onCmdTabSwitch(int index);

public:
	// Shows the main window's toolsets. This method needs to be called after
	// after the app is created so that the plugin toolset can be properly
	// constructed.
	virtual void i_showToolsets();

protected:
	/// Updates the title using the application name, database name and current viewport name.
	virtual void updateTitle();

private:
	/// Undefined copy constructor (this class does not have copy semantics).
	SAMBasicMainWindow(const SAMBasicMainWindow& source);

	/// Undefined assignment operator (this class does not have copy semantics).
	SAMBasicMainWindow& operator=(const SAMBasicMainWindow& source);

	/// Menu bar.
	QMenuBar* menubar; // 272, 34

	/// dock site for toolbars
	QDockWidget* topdock; // 280, 35
	QDockWidget* bottomdock; // 288, 36
	QDockWidget* leftdock; // 296, 37
	QDockWidget* rightdock; // 304, 38

		/// Prompt area (used for work in progress and modes processing).
	SAMPromptArea* promptArea; // 312, 39

	/// Pointer to the help toolset.
	SAMToolsetGui* helpToolset; // 320, 40

	/// Help Toolset Location Options.
	uint helpToolsetOpts; // 328, 82

	///// List of the ubiquitous toolsets..
	//QObjectList toolsetManagers; // 336

	/// List of the module toolsets.
	QObjectList moduleToolsetManagers; // 360

	/// List of the module's GUI object manager pointers.
	QObjectList moduleManagers; // 384

	/// Toolbar list for controlling visibility of toolbars.
	QObjectList toolbarList; // 440

	///// List of flags indicating location of toolset.
	//cowListUint toolsetOptions; // 464

	/// Pointer to the tools menu pane.
	SAMMenu* toolsMenuPane; // 496, 62

	/// Pointer to the tools menu title.
	// not need SAMMenuTitle* toolsMenuTitle; // 504, 63

	/// Pointer to the plugin toolset.
	SAMToolsetGui* pluginToolset; // 512, 64

	/// Messaging area tab book.
	QTabWidget* tabBook;

	/// Messaging area.
	QTextEdit* messageArea;

	/// Message area tab item.
	int msgAreaItem;

	/// History Command area tab book.
	QTabWidget* historyCommandWidget;
	///History Command area.
	QTextEdit* historyCommandArea;
	/// /History Command  area tab item.
	int historyCommandAreaItem;

	/// Command line interface.
	SAMCli* commandArea; // 544, 68
	int cliItem; // 552, 69

	/// Container for the context bar.
	QHBoxLayout* contextArea; // 560, 70

	// Function that will update the context bar after the
	// plugin toolset is constructed.
	contextBarCB m_updateContextBarModuleLists; // 568, 71

	/// Container for the module toolbox.
	QWidget* toolboxArea; // 576, 72

	/// Container for the model tree.
	QVBoxLayout* modelTreeArea; // 584, 73
	QVBoxLayout* rightTableArea; // 584, 73

	/// Tab book used by the tree toolset GUI.
	QTabWidget* m_treeTabBook; // 592, 74
	QTabWidget* m_rightTabBook; 
	QScrollArea* scrollArea;

	/// Container for the canvas.
	QWidget* canvasArea; // 600, 75
	QStackedWidget* canvasAreaMain;
	cowIntTableString canvasAreaModuleMap; //displayNewRenderModuleName is not null , module switch windows 
	int canvasNum = -1;

	/// Splitter to separate the toolbox/canvas from the message area/CLI
	QSplitter* splitter; // 608, 76

	/// Module registration lists.
	cowListString displayedModuleList; // 648
	cowListString moduleList; // 680
	cowListString i18nModuleList; // 712
	cowListString initCommandList; // 744
	cowListString loadedCommandList; // 776

	//ccs
	cowListString addTabNames;
	QLineEdit* lineEdit;

	// Flag indicating whether the right column is currently hidden
	bool isRightColumnHidden;
};
#endif