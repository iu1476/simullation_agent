#ifndef cmdGKerClient_h
#define cmdGKerClient_h

#include <QObject>
#include <cmdGKerClntBase.h>

class cmdGKerClient : public QObject, public cmdGKerClntBase
{
    Q_OBJECT

Q_SIGNALS:
    void onReplyReceived();

public:
    // constructor
    cmdGKerClient();

    // destructor
    virtual ~cmdGKerClient();

public:
    virtual int CommandReply(const void*);

    virtual int EvalCommandReply(const void*);

    virtual int MultiLineCommandReply(const void*);

    virtual int SetTriggerReply(const void*);

    virtual int DeleteMacroReply(const  void*);

    virtual int StartRecordingMacroReply(const  void*);

    virtual int StopRecordingMacroReply(const  void*);

    virtual int RunMacroReply(const  void*);

    virtual int GetMacroListReply(const  void*);
};

#endif