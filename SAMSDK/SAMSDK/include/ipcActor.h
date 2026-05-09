#ifndef ipcActor_h
#define ipcActor_h

class ipcServer;
class ipcScopedMsg;
class ipcClient;

// Begin local includes 
#include <ipcQue.h>
#include <ipcIdent.h>
#include <cowListUint.h>

class ipcSocket;
typedef ipcClient* clientP;
typedef ipcScopedMsg* msgP;

COWLIST_DECL(clientP, clientListType)
COWLIST_DECL(msgP, repMsgListType)

class ipcActor : private ipcQue
{
    friend class ipcServer;
    friend class ipcClient;

public:

    //  constructors/destructors
    ipcActor(const ipcIdent myid, const ipcSocket& sock,
        bool ipcEnabled, bool enWP = false);

    virtual ~ipcActor();

    virtual void initialize();
    virtual int  completeStartup();

    virtual bool inGui() = 0;

    // method to return actor's id
    const ipcIdent& GetId() const { return actorId; }

    //  Interface to the ipc to receive messages.  This is the only ipc
    //  processing actors will do since they will not send or respond
    //  to messages.  They only receive messages on behalf of their roles  

    int Receive(ipcIdent mt = 0);

    // make the context variables accessible
    ipcClient* GetPendReply() const { return pendReply_; }
    void SetPendReply(ipcClient* reply) { pendReply_ = reply; }

    ipcScopedMsg* GetCurrMsg() const { return currMsg_; }
    void SetCurrMsg(ipcScopedMsg* msg) { currMsg_ = msg; }

    inline int GetNumPending() { return numPending; }

    // make This pointer accessible
    static ipcActor* This;

    // make privately inherited member function accesible
    ipcQue::deq;

protected:

    //  actor thread main routine.  This routine will set the actor
    //  context for the thread.  It will then call a loop around a call to
    //  receive until a method return tells it to stop.  

    void roleStartUp();
    void Main();

    int numPending; // 100, 25

private:

    // copy constructor and assignment not provided
    ipcActor(const ipcActor&);
    ipcActor& operator = (const ipcActor&);

    // private method called by receive to check for errors
    void CheckReceive(const ipcScopedMsg&);

    //  Role table manipulation methods.  Register Role is called by
    //  ipcServer when new role servers are constructed.  UnRegisterRole
    //  removes a role from the list upon destruction and FindRole is
    //  used to scan the list to retrieve the role given an id.

    static void RegisterRole(ipcIdent, ipcServer*);
    static void UnRegisterRole(ipcIdent);
    static ipcServer* FindRole(const ipcIdent&);

private:

    // private data members
    ipcScopedMsg* currMsg_; // 104, 13
    ipcClient* pendReply_; // 112, 14
    const ipcIdent actorId; // 120, 30


    // Typedef for node entries.  Each actor will point to a list
    // of node enties for the various role servers it declares.  Each
    // role server will call the register function on construction with
    // an ipcServer pointer and role server id.

    struct RoleTblNode
    {
        ipcIdent	id;
        ipcServer* tblent;
        RoleTblNode* next;
    };

    struct pendingMsgInfo
    {
        ipcIdent	m;
        ipcVehicleType v;
        bioIdevice* ms;
        ipcScopedMsg* sm;
    };

private:

    cowListUint			replyMsgIds; // 128, 
    clientListType		clientList; // 160,
    repMsgListType		deqMsgs; // 192
    cowListUint			deqMsgIds; // 224
    cowListUint			deqVTIds; // 256
    pendingMsgInfo** pendingMsgs;       // arr of pending messages, 288, 36
    int numSlots; // 296, 74
    
    static RoleTblNode* rtbl;      //arr of node lists indxd by actor
    int GetPendingMsg(pendingMsgInfo&);
    void SetPendingMsg(const pendingMsgInfo&);
    void IncrPendingMsg(int incr = 50);
};

#endif