/* -*- mode: c++ -*- */
#ifndef  ipcScopedMsg_h
#define  ipcScopedMsg_h
// 
// Forward Declarations
// 

class ipcScopedMsg;


// 
// Includes
// 

// Begin local includes 

#include <ipcReply.h>
#include <ipcServer.h>
#include <ipcVehicleType.h>
#include <ipcIdent.h>

class bioIfilter;

class ipcScopedMsg
{
    //  friends need access to the scoped message data members to
    //  perform the various error checks during send/receive
    //  processing.

    friend class ipcActor;
    friend class ipcClient;
    friend class ipcServer;
    friend class ipcQue;

public:

    ipcScopedMsg(bioIfilter&);
    ~ipcScopedMsg();

private:

    // Is there a Reply?
    bool HasReply() const { return cp.HasValue(); };

    //  returns an ipcReply of the constructed component
    const ipcReply& GetCompPtr() const;

    // data members used by IPC send/receive processsing

    ipcReplyCOW           cp;       // ipcReply constructed on heap
    void* msgP;     // msg component for non obj_Objects 16, 2
    ipcIdent              msg_type; // actor/role/method msg id,24
    ipcIdent              act_id;   // calling actor id,28
    ipcVehicleType        vt;       // message vehicle type,32

    const ipcServer::ReturnEntry* ret_id;  // actor/role/method id of reply 40

    typTypeTag           arg_ct;    // argument component type of message 48
    typTypeTag           actual_ct; // actual component type of message 52

    uchar            reply_called;   // flag used to err check send/receive,56
    uchar            receive_called; // flag used to err check send/receive,57
    ipcScopedMsg* prev_msg;       // ptr to previous message on stack,64
};

#endif /*ipcScopedMsg_h*/