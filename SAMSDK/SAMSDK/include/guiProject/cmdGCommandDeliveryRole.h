/* -*- mode: c++ -*- */
#ifndef cmdGCommandDeliveryRole_h
#define cmdGCommandDeliveryRole_h

//
// Begin Local Includes
//
#include <QObject>
#include <cowListString.h>
#include <cowList.h>
#include <ipcReply.h>
#include <cmdCReply.h>
#include <sesGCurrentContext.h>
#include <omiSingleton.h>
#include <omnCallback.h>
#include <omuPrimTuple.h>
#include <sesCCanvasEnums.h>
//
// Forward Declarations
//

class cmdGCommandDoneCB;
class QString;
class cmdGWipReporter;
class sesGCurrentViewProxy;
class omuPrimList;
class omuArguments;
class omuPrimPath;

// typedefs
// class to hold send command info so it can be stored in a list to maintain command order
class cmdGCmdInfo
{
public:
    QString		    cmd;
    cmdGCommandDoneCB* cb;
    bool		    wtr;
    bool		    wtj;
    //
    // Constructor.
    //
    cmdGCmdInfo(
        const QString& _cmd,
        cmdGCommandDoneCB* _cb,
        bool  _writeToReplay,
        bool  _writeToJournal
    ) :
        cmd(_cmd), cb(_cb), wtr(_writeToReplay), wtj(_writeToJournal)
    {};
    cmdGCmdInfo() :
        cb(0), wtr(true), wtj(true)
    {};
    bool operator == (const cmdGCmdInfo& rhs) const
    {
        return cmd == rhs.cmd && cb == rhs.cb && wtr == rhs.wtr && wtj == rhs.wtj;
    }
    bool operator != (const cmdGCmdInfo& rhs) const
    {
        return !(*this == rhs);
    }
};

COWLIST_DECL(cmdGCmdInfo, CmdInfoListType)
//
// Class definition
//
class cmdGCommandDeliveryRole : 
    public QObject,
    public omiSingleton<cmdGCommandDeliveryRole>
{
    Q_OBJECT
    friend class omiSingleton<cmdGCommandDeliveryRole>;
private:

    cmdGCommandDeliveryRole();

public:
    // Public Interface to find the singleton instance of this Role

    // Constructors, Destructor

    ~cmdGCommandDeliveryRole();

    //
    // Interface to submit a command to the ker component of this role
    //
    void SendCommand(const QString&, cmdGCommandDoneCB* = 0, bool writeToReplay = true, bool writeToJournal = false, bool waitForReply = true);
    cmdCReply* EvalCommand(const QString&);
    void SendCliCommand(const QString&, cmdGCommandDoneCB* = 0);
    void SyncSendCommand(const QString& cmd, bool writeToReplay = true, bool writeToJournal = false);
    void SetTrigger();
    void SoftInterrupt();
    void ReturnStopValue();
    void ReturnInputValue(const QString& inputVal);
    void ReturnInputValues(const omuPrimList& inputVals);
    void ReturnWarningReplyValue(const QString& btnPressed);
    void ReturnLicenseReplyValue(const QString& btnPressed);
    void SetGuiTestActive(bool);

    omuPrimitive* getMethodValue(const omuPrimPath*, const QString& methodName, omuArguments& args);

    int OkToSend();
    void NotifyOnNoPendingCommands(omnCallback<bool>* CB);
    // call the callback when there no more pending commands.
    // the bool in the callback indicated sucess or failure of the
    // commands.

    QString CurrentModel() const;
    sesGCurrentContext CurrentModelContext() const;

    // Is there a Reply?
    bool HasReply() const { return reply.HasValue(); };
    const ipcReply& GetCmdReply() const;
    void SetCmdReply(const ipcReply& res);
    void SetEvalCmdReply(const cmdCReply* res);

    QString CurrentViewCmd() const;
    QString	CurrentViewLayerCmd();

    void InterruptKernel() const;
    void SetTrigger(unsigned int handle);

    cmdGWipReporter* GetGWipReporter();

    QString GetExceptionReport(const nexException&) const;
    QString GetExceptionReportHeader() const;

    int DeleteMacro(const QString*);
    int StartRecordingMacro(const cowListString*);
    int StopRecordingMacro();
    int RunMacro(const QString*);

    omuPrimTuple* GetMacroList();
    void SetMacroListReply(const omuPrimTuple*);

    const QString& GetRunMacroReply();
    void SetRunMacroReply(const QString*);

public Q_SLOTS:
    int onCommand(QObject*, uint, void*);
public:
    void processGetInput(bool tf) { inGetInput = tf; }
    bool InGetInput() const { return  inGetInput; }

private:
    cmdGWipReporter* GWipReporter; // 16, 2
    static cmdGCommandDoneCB* staticCB;
    unsigned int triggerHandler; // 24, 6

    // produced by cmdGKerClient
    // consumed by cmdGCommandDoneCB
    ipcReplyCOW reply; // 32

    cmdCReply* evalReply; // 48, 6
    omuPrimTuple macroList; // 56
    QString runMacroReply; // 216, 27; 224, 28

    CmdInfoListType cmdInfoList; // 232,
    sesGCurrentViewProxy* currentViewProxy; // 264, 33
    QString layerName; // 272, 34; 280, 35
    sesCViewManipEnm viewManipMode; // 288, 72
    static void CurrentViewCB(void*, bool);
    bool currentViewRegistered; // 292, 292
    bool inGetInput; // 293, 293
};

class cmdGCommandDeliveryQueue
{
public:
    //
    // Interface to construct a singleton command queue for the CLI
    //
    cmdGCommandDeliveryQueue();
    void QueueCommand(const QString&, cmdGCommandDoneCB* = 0);
};

#endif  // #ifdef cmdGCommandDeliveryRole_h