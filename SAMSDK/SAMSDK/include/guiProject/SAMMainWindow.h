#ifndef SAMMainWindow_h
#define SAMMainWindow_h

#include <SQTIAPI.h>

#include <cowList.h>
#include <cowListString.h>
#include <cowListUint.h>
#include <cowIntTableString.h>

#ifdef _WINDOWS
#include <QtitanRibbon.h>
#include <DevMachines/QtitanBase>
#include <DevMachines/QtitanRibbon>
#include <DevMachines/QtitanFastInfoset>
#include <DevMachines/QtitanStyle>
#else
#include <QMainWindow>
#endif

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

#ifdef _WINDOWS
class SQTIAPI SAMMainWindow : public RibbonMainWindow
#else
class SQTIAPI SAMMainWindow : public QMainWindow
#endif
{
	friend class SAMApp;
	Q_OBJECT
public:
	/// Constructor.
	SAMMainWindow(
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
	~SAMMainWindow();

	// 0/1 = don't/do terminate the GUI
	// terminate callback procedure
	// client data
	typedef int (*TerminateProc)(void*);
	typedef int (*TerminateDropProc)(const QString&);

	// terminate callback procedure
	// client data for the procedure
	void AddTerminateCallback(TerminateProc, void*);
	void AddTerminateDropCallback(TerminateDropProc);

	/// Returns the displayed name at the given position in the list.
	virtual QString getDisplayedNameAtIndex(int index) const;

	/// Returns the module name for the given displayed name.
	virtual QString getModuleName(const QString& displayedName) const;

	virtual int getNumModules() const;

	/// Registers a toolset that is always available in the main window.
	virtual void registerToolset(
		SAMGuiObjectManager* tool,      ///< Pointer to the object being registered.
		uint opts                     ///< Options for creating toolset GUI components.
	);

	// Called by AFXModuleGui in order to create a unique list of all tooselts used by modules.
	virtual void i_registerModuleToolset(
		SAMGuiObjectManager* toolset		//< Pointer to the toolset being registered.
	);

	// Registers the module gui after it is loaded
	virtual void i_registerModuleGui(
		SAMGuiObjectManager* module		//< Pointer to the module being registered.
	);
	typedef void (*contextBarCB)();
	virtual void i_setContextBarCB(contextBarCB func);

	/// Returns a pointer to the menubar.
	virtual QMenuBar* getMenubar() const;
	
	/// Returns a pointer to the tools menu pane.
	virtual SAMMenu* getToolMenuPane() const;

	// Returns the list of registered modules.
	virtual QObjectList getModules() const;

	/// Returns the module specified by the given name argument.
	virtual SAMModuleGui* getModule(
		const QString& name    ///< A String that specifies the module to get.
	) const;

	/// Returns a pointer to the context bar container.
	virtual QHBoxLayout* getContextBar() const;

	/// Returns a pointer to the prompt area.
	virtual SAMPromptArea* getPromptArea() const;

	/// Writes a string to the message area.
	virtual void writeToMessageArea(const QString& message);

	/// Set text color of the message area
	virtual void setMessageAreaTextColor(const QColor& color);

	/// Writes a string to the history command area.
	virtual void printPyLog(const QString& command);

	virtual void printSelected(const QString& command);
	// Writes a string to the CLI output area.
	virtual void writeToCliOutput(const QString& message);

	/// Appends a new tab item to the tree toolset tab book and returns a
	/// vertical frame managed by the new tab item; you must call create()
	/// on the vertical frame after you construct all its child widgets.
	virtual QWidget* appendTreeTab(
		const QString& text,  ///< Text to be shown in the new tab item.
		const QString& name     ///< Name of the new tab item.
	);

	/// Sets the modules that are applicable to the given tree tab. When switching modules,
	/// if the current tab is applicable to the new module, it will remain current. When
	/// a tree tab is created, it is applicable to all modules--use this method to set the
	/// applicability to only certain modules.
	virtual void setApplicabilityForTreeTab(
		const QString& name,        ///< Name of the tab item.
		const QString& moduleNames  ///< A String containing module names separated by commas.
	);

	/// Sets the modules in which a tree tab is visible. When switching modules, if the
	/// tab has not been specified to be visible in the new module, the tab will be hidden;
	/// otherwise it will be shown. When a tree tab is created it is visible in all
	/// modules--use this method to set the visibility to only certain modules.
	virtual void setVisibilityForTreeTab(
		const QString& name,         ///< Name of the tab item.
		const QString& moduleNames   ///< A String containing module names separated by commas.
	);

	// Sets the current tab and tab visibility based on the current module.
	// Called by the ubi_TreeToolsetGui's onModuleChanged method.
	virtual void setTreeTabsForCurrentModule();

	// Returns a pointer to the container for the drawing area.
	virtual QWidget* i_getCanvas() const;

	// Shows or hides the tab book used by the tree toolset.
	virtual void i_showTreeTabBook(
		bool show       // Specify true to show or false to hide the tab book.
	);

	// Returns true if the tab book used by the tree toolset is shown.
	virtual bool i_isTreeTabBookShown() const;

	// Returns a pointer to the CLI area.
	virtual SAMCli* i_getCli() const;

	// Returns a procedure form given the form's class name.
	virtual SAMProcedureForm* i_getProcedureForm(
		const QString& formNm ///< Class name  of the form.
	);

	// Returns a  form given the form's class name.
	virtual SAMForm* i_getForm(
		const QString& i_formNm       ///< Class name  of the form.
	);

	// Returns a  procedure given the procedures's class name.
	virtual SAMGuiMode* i_getProcedure(
		const QString& procNm	        ///< Class name  of the procedure.
	);

	// Returns the name of the current procedure or an empty string if none.
	virtual QString i_getCurrentProcedureName() const;

	// Returns the kernel initialization string for the given module.
	// May be empty if already loaded.
	virtual QString i_GetKernelInitializationCommand(const QString& modNm);

	// Returns list of displayed module names used in context bar combo.
	virtual cowListString i_getDisplayedModuleList() const;

	// Returns list of translated module names used in context bar combo.
	virtual cowListString i_getI18nModuleList() const;

	///< Displayed module name (English).
	virtual QString i_getI18nName(const QString& displayedName) const;

	virtual void addRightTableWidget(QWidget*, QString name);
	//If the module has a value,it can be used to 
	//control the switching of the current rendering window
	virtual void addCanvasArea(QWidget* qw, QString moduleName = "");
	virtual void insertCanvasArea(int indexValue, QWidget* qw, QString moduleName = "");
	virtual void setCanvasArea(int indexValue);
	virtual cowIntTableString getCanvasAreaModuleMap() const;

	virtual void setRightQLineEdit(QLineEdit*);

signals:
	void onSwitchOdbSignal(const QString&);
	void onEditOdb(const QString&);

public:
	// Shows the main window's toolsets. This method needs to be called after
	// after the app is created so that the plugin toolset can be properly
	// constructed.
	virtual void i_showToolsets();

public:
	/// List of the ubiquitous toolsets..
	QObjectList toolsetManagers; // 336

	/// List of flags indicating location of toolset.
	cowListUint toolsetOptions; // 464

protected:
	/// Main window events
	void closeEvent(QCloseEvent* event);
	void dragEnterEvent(QDragEnterEvent* event);
	void dropEvent(QDropEvent* event);

private:
	/// Undefined copy constructor (this class does not have copy semantics).
	SAMMainWindow(const SAMMainWindow& source);

	/// Undefined assignment operator (this class does not have copy semantics).
	SAMMainWindow& operator=(const SAMMainWindow& source);

	TerminateProc terminateProc;	// 808, 101 termination callback procedure
	void* terminateData;	// 816, 102 client data for the procedure
	TerminateDropProc terminateDropProc;
};
#endif