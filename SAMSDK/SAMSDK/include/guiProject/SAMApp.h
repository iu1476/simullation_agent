#ifndef SAMApp_h
#define SAMApp_h

#include <SQTIAPI.h>
#include <SAMCmdLineOptions.h>
#include <cowMapString2String.h>
#include <QApplication>
#include <ipcSocket.h>

// Forward declarations
class SAMApp;
class SAMMainWindow;
class SAMMenu;
class SAMToolBar;
class ipcActor;

/*
typedef void (*dispatchHookPtr)(QObject* receiver, QEvent* event);
*/

#if defined(qApp)
#undef qApp
#endif
#define qApp (static_cast<SAMApp*>(QCoreApplication::instance()))

class SQTIAPI SAMApp : public QApplication
{
	friend int SAMmain(int argc, char* argv[]);
	Q_OBJECT

public:
	SAMApp(int& argc, char** argv);

	virtual ~SAMApp();

public:

	/// Returns a pointer to the application.
	static SAMApp* getSAMApp();

	SAMMainWindow* getSAMMainWindow();

	/// Returns the product name.
	QString getProductName() const { return m_productName; }

	/// Returns the major, minor, and update numbers.
	void getVersionNumbers(
		int& majorNumber,     ///< Version number.
		int& minorNumber,     ///< Release number.
		int& updateNumber     ///< Update number.
	) const;

	/// Returns true if this is a prerelease.
	bool getPrerelease() const { return m_prerelease; }

	/// Returns the command string that will be issued upon application startup.
	virtual QString getKernelInitializationCommand() const;

	/// Initializes the application and connects to the kernel.
	void init();

	/// Creates windows for the application.
	void create();

	/// Locks the GUI (normally used during command and mode processing).
	void lock();

	/// Unlocks the GUI.
	void unlock();

	/// Returns true if the GUI is locked or false if otherwise.
	bool isLocked() const { return lockCount > 0; }

	/// Runs the main application event loop until stop() is called,
	int run();

	/// Schedule a refresh
	void refresh();

	// Completes the startup processing.  Necessary when one of the 'run__'
	// methods is not used to run the application.
	int completeStartup();

	bool GetAPP() { return isApp; };

public:
	void runUntilWithLock(uint& condition);

protected:
	virtual bool notify(QObject*, QEvent*) override;

private:
	/// CAE: Lock GUI with modal behavior but remain in the main event loop.
	void lockWindow(QWidget* window, bool = true);

	/// CAE: Release modal behavior from the given window.
	void unlockWindow(QWidget* window);

public:
	// Sets the only window that can receive events when the GUI is locked.
	void i_setEventReceiverDuringLock(QWidget* receiver)
	{
		eventReceiver = receiver;
	}

	// Returns the only window that can receive events when the GUI is locked.
	QWidget* i_getEventReceiverDuringLock() const { return eventReceiver; }

	SAMCmdLineOptions i_optionValues; // 1048

	static void i_setActorInitFct(ipcActor* (*)(const ipcSocket&));

	///< Pane to be added into list.
	void i_addPane(SAMMenu* pane);

	///< Pane to be removed from list.
	void i_removePane(SAMMenu* pane);

	///< Toolbar to be added into list.
	void i_addToolBar(SAMToolBar* toolbar);

	///< Toolbar to be removed from list.
	void i_removeToolBar(SAMToolBar* toolbar);

public Q_SLOTS:
	void onTmrShowHourglass();

protected:

	// Was the application run from a Python script?
	bool i_pythonStartup; // 1912

	void i_notPythonStartup() { i_pythonStartup = false; }

private:

	// Has the startup processing completed?
	bool i_startupComplete; // 1913

	bool isApp;

private:

	/// Undefined copy constructor (this class does not have copy semantics).
	SAMApp(const SAMApp& source);

	/// Undefined assignment operator (this class does not have copy semantics).
	SAMApp& operator=(const SAMApp& source);

private:
	// Members:

 /// Lock count modified by lock() and unlock().
	int    	lockCount; // 1916, 479

	/// Application's version number.
	int		m_majorNumber; // 1920, 480

	/// Application's release number.
	int		m_minorNumber; // 1924, 481

	/// Application's update number.
	int		m_updateNumber; // 1928, 482

	/// Application's product name.
	QString m_productName; // 1936, 242; 1944, 243

	/// Flag indicating if this is a prerelease.
	bool	m_prerelease; // 1952

	/// Flag indicating if finalized has been called.
	static bool finalized;

	ipcSocket socketKernel; // 1956
	int port;
	/// Initialize actor procedure.
	static ipcActor* (*initializeActorProc)(const ipcSocket&);

	/*todo
	/// Pointer to function to call after every event.
	static dispatchHookPtr postDispatchHook;
	*/
	QWidget* eventReceiver;    ///< The only window that can receive events when the GUI is locked.

	QObjectList  menuPanes; // 1968

	QTimer* waitCursorTimer; // 2016, 252

	QObjectList  toolbarGroups; // 1980 
};

#endif