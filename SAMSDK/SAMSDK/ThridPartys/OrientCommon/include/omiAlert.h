#ifndef omiAlert_h
#define omiAlert_h

// Begin local includes
#include <omiSingleton.h>
#include <omitypes.h>

// Define signals that are not supported by Windows.
#    define SIGCONT 18
#    define SIGTSTP 20
#    define SIGUSR1 10
#    define SIGUSR2 12

enum omiAlertEnm
{
    omi_SIGINT,   // interrupt (Ctrl/C from keyboard)
    omi_SIGTERM,  // termination (default signal from kill)
    omi_SIGTSTP,  // stop signal from tty
    omi_SIGCONT,  // continue a stopped process
    omi_SIGUSR1,  // application-defined signal 1
    omi_SIGUSR2   // application-defined signal 2
};
static const int omi_SIGEXIT = omi_SIGUSR2 + 1;  // End the Listenter.

class omiAlertListener;
typedef omiSingleton<omiAlertListener> omiAlertListenerSingleton;
class omiAlertListener : public omiAlertListenerSingleton
{
    omiAlertListener();
public:
    ~omiAlertListener();

    // Listener interface
    typedef void (*Handler)(int);
    void SetHandler(omiAlertEnm, Handler);

    void Arm();    // Activate alerts
    void Disarm(); // Deactivate alerts
    unsigned int GetHandle() const { return handle; }
    bool IsArmed() const { return handle; }

private:

    Handler handlers[omi_SIGEXIT];
    unsigned int handle;

    friend class omiSingleton<omiAlertListener>;
    void* thread;
    //static omiUint32_t __stdcall msgQueue(void*);
};

class omiAlertTrigger
{
public:

    omiAlertTrigger(unsigned int h) : handle(h) {}
    void Alert(omiAlertEnm) const;

private:
    // Handle is process id on POSIX, thread id on Windows
    unsigned int handle;
};

#endif // omiAlert_h