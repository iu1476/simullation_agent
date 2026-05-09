/* -*- mode: c++ -*- */
#ifndef cmdKWipReporter_h
#define cmdKWipReporter_h

//
// Forward Declarations
//
class QString;
class cmdKGuiClntBase;
class cmdCMessageType;

//
// Begin System Includes
//
#include <QElapsedTimer>

//
// Begin Local Includes
//
#include <cmdCWipReporter.h>
class aioostream;

//
// Class definition - cmdKWipReporter
//
class cmdKWipReporter : public cmdCWipReporter
{
public:
    static int commandActive;
    cmdKWipReporter(aioostream* pJournalStream);
    // stream is received by pointer to make it explicit at invocation time
    // that it can be changed by this class.
    ~cmdKWipReporter();

    void SetGuiProxy(cmdKGuiClntBase*);
    cmdKGuiClntBase* getGuiProxy() { return m_pProxy; }
    // Called at the end of abaqus startup, after the GUI is ready, so that 
    // this class knows how to send notifications to the GUI

    // Interface to update the current Milestone message 
    void Milestone(const QString&);
    void Milestone(const cmdCMessageType&);
    void Milestone(const QString&, const QString&, int, int);
    void Milestone(const QString&, int);

    // Interface to write a Landmark message 
    void Landmark(const QString&);
    void HistoryLandmark(const QString&);
    void PrintSelected(const QString&);
    void Print(const QString&);
    void Landmark(const cmdCMessageType&);

    // Interface to abort the current command with an Error message
    // Note: this method with NEVER return!!!
    void Error(const QString&, wiperrorLevelEnm errLevel = wip_ERROR_DEFAULT);
    void ErrorList(const cowListString&, wiperrorLevelEnm errLevel = wip_ERROR_DEFAULT);

    // Interface to write an Informational message 
    void Warning(const QString&);
    void WarningList(const cowListString&);
    void Warning(const cmdCMessageType&);

    // Interface for facility messages internationalization
    void FacilityMessage(const QString& defaultText, int postType, int facId, int msgId, omuPrimTuple& msgArgs);

    void Verbose(const QString&);

    //  Interface to display user-requested text
    void Display(const QString&);   // Interface to soft interrupt

    // Interface to soft interrupt
    int Interrupted(void);
    void CommandDone(void);
    void InterruptedThrow(void);

    // Interface to set the rpyState journal stream pointer. The 
    // rpyState stream is used to optionally capture output in the
    // rpyState file during HKS testing
    void SetRpyStateJournalStream(aioostream* pRpyStateJournalStream);

    // Called to surround kernel intensive processing so wip messages will print to prompt
    void ProcessStart();
    void ProcessComplete();

private:
    aioostream* const m_pJournalStream; // 16, 2
    // Pointer is const to avoid deleting object from this class
    aioostream* m_pRpyStateJournalStream; // 24, 3
    // Pointer is not const since we do need to change it's value
    cmdKGuiClntBase* m_pProxy; // 32, 4
    // Pointer to the proxy to the GUI. NULL while not yet
    // attached to the GUI or if running without a GUI

    bool m_bSentStop; // 40
    bool m_bFeedbackEnd; // 41
    // If this class was not a singleton we would need to make these two
    // variables static (to guarantee that no unexpected messages are 
    // exchanged between GUI and KER)

    QElapsedTimer m_interruptedTimer; // 48

    // Timer used by Interrupted() to avoid sending queries for
    // the Stop button state excessively, which could lead to
    // performance issues and possible GUI/Kernel dead-lock.
};

#endif //#ifdef cmdKWipReporter