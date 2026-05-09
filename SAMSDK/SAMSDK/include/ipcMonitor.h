/* -*- mode: c++ -*- */
#ifndef ipcMonitor_h
#define ipcMonitor_h

//
// Forward Declarations
//

class ipcActor;

//
// Includes
//


// Begin local includes
#include <QThread>

#include <ipcSocket.h>
#include <ipcIdent.h>
#include <omiSingletonExplicit.h>

class MonitorThread : public QThread
{
    Q_OBJECT

public:

    MonitorThread(QObject* parent, const ipcSocket&, bool ipcEnable);
    virtual ~MonitorThread();

Q_SIGNALS:
    void readyRead();

protected:
    void run() override;

private:
#ifdef _WIN32
    unsigned long long m_fd;
#else
    int m_fd;
#endif
};

class ipcMonitor 
    :   public QObject,
        public omiSingletonExplicit<ipcMonitor>
{
    Q_OBJECT

    friend class ipcActor;

    // The following constructor must be called exactly
    // once before the Instance() method is called. It may be called only
    // within the ipcActor constructor. The boolean
    // argument, is for use with noGui mode. The only method supported in
    // this mode is the Display method, which returns a null pointer to
    // indicate that there is no X display connection. This was added to
    // provide an interface to the limited i18n functionality to sense
    // when X is available using the same interface in the Kernel and GUI.

    ipcMonitor(const ipcSocket&, ipcActor*, bool, bool);

public:

    ~ipcMonitor();
    // Set XtInputCallbackProc on input socket
    void UnsetInputCallback();
    void SetInputCallback();

    void SAMMainLoop();
    void ShutDown(int exitCode = 0);

    void AddChore();

    /* todo
    int onSocketRead(QObject*, FXSelector, void*);
    int onChore(QObject*, FXSelector, void*);
    */

    // Wait for socket connection to be closed:
    // 0  closed normally
    // 1  timed out
    // 2  unread messages
    // 3  error detected
    int WaitForConnectionClose();

    // Check if an interrupt message was received. This should be used
    // only in the Kernel.
    bool CheckForInterrupt(ipcIdent mt);

public Q_SLOTS:
    void onChore();
    void onSocketRead();
private:

    bool choreUsed;
    bool connected;
    bool enableChore;
    bool processEvents;	// flag to continue event loop

    ipcSocket socket;
    ipcActor* theActor;

    MonitorThread* m_thread;
};

#endif /*ipcMonitor_h*/