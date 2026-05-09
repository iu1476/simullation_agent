#ifndef  ipcClient_h
#define  ipcClient_h

// Begin local includes 
#include <ipcIdent.h>
#include <ipcVehicleType.h>
#include <typTypeTag.h>

class ipcClient
{
    friend class ipcActor;
public:
    static ipcClient* Instance();
    static void Finalize();
    virtual ~ipcClient();

    typedef struct VehicleTblEntry
    {
        ipcIdent        mt;          // method type id 
        ipcVehicleType  vt;          // method vehicle type
        typTypeTag     arg_ct;       // method component type
    } VehicleTblEntry;

    //  method to find vehicle type of a specific actor/role/method id
    static ipcVehicleType FindVT(const ipcIdent);

    //  method to find message argument component  type of a 
    //  specific actor/role/method id
    static typTypeTag FindArgType(const ipcIdent);
    ipcIdent GetId() const { return id; }

    void SendEvent(const ipcIdent,          // actor/role/method message id 
        const void*,             // msg component pointer
        typTypeTag) const;       // msg type tag

    void SendSafeEvent(const ipcIdent,          // actor/role/method message id 
        const void*,             // msg component pointer
        typTypeTag) const;       // msg type tag

protected:
    //  constructor used for derived classes
    ipcClient(const ipcIdent, const VehicleTblEntry*);

    //  The following methods are the various send/receive methods of the 
    //  IPC messaging system.  These methods are used by the derived
    //  role clients enabling them to send messages to the role.  
    void SendDirective(const ipcIdent,       // actor/role/method message id 
        const void*,          // msg component pointer
        typTypeTag) const;    // msg type tag

    int SendRequest(const ipcIdent,       // actor/role/method message id 
        const void*,          // msg component pointer
        typTypeTag,          // msg type tag
        ipcClient&,			// reply object to invoke reply mthd
        const ipcIdent);		// message return type tag

    void SendEnvelope(const ipcIdent,     // actor/role/method message id 
        const void*,        // msg component pointer
        typTypeTag,        // msg type tag
        ipcClient&,        // reply object to invoke reply mthd
        ipcVehicleType = DIRECTIVE_ENV); // Envelope type

    static ipcClient* instance_;

private:
    // explicitly not provided
    ipcClient(const ipcClient&);
    ipcClient& operator = (const ipcClient&);

    //  SendRequest will call ReceiveReply to await the reply from the
    //  actor's transient que.  When the reply commes in, the message type
    //  will be matched in the list to give the reply to the appropriate client.
    //  This is needed to handle sending a request while waiting for a reply
    //  which can occur due to safe event processing
    int ReceiveReply();


    //  virtual method that is redefined by each client to invoke correct
    //  method.
    virtual int CallMemFunc(ipcIdent, const void*) = 0;

    // Typedef for node entries.  Each actor will point to a list
    // of node enties for the various clients it declares.  Each
    // client will pass its id and vehicle table upon construction.
    struct VehicleTblNode
    {
        ipcIdent id;
        const ipcClient* mythis;
        const VehicleTblEntry* tblent;
        VehicleTblNode* next;
    };

private:
    static VehicleTblNode* VTtbl;      //arr of node lists indxd by actor
    const ipcIdent        id;           // role  client's id
    ipcClient* prev_reply;  // per thread context reply stack 

};
#endif /*ipc_Client_h*/
