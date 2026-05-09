#ifndef  ipcServer_h
#define  ipcServer_h

// Begin local includes 
#include <ipcIdent.h>
#include <ipcVehicleType.h>
#include <typTypeTag.h>

class ipcServer
{

    //  actors need access to role since actors function to service their roles
    //  with messages from the queue
    friend class ipcActor;
    friend class ipcClient;

public:
    virtual ~ipcServer();

    // struct used to store information about replies.  It saves the
    // reply method id and the reply method arg component type.
    typedef struct ReturnEntry
    {
        ipcIdent     ret_mt;      // method id to process reply
        typTypeTag   ret_ct;      // method component type

    } ReturnEntry;

    //  Struct definition for entries in the method table.  For role
    //  servers, each method will contain an id, a vehicle type, the
    //  method arg component type as well as a pointer to a list of
    //  possible returns which is used for envelopes and request.  
    typedef struct VehicleTblEntry
    {
        ipcIdent        mt;          // method type id 
        ipcVehicleType  vt;          // method vehicle type
        typTypeTag      arg_ct;      // method component type
        ReturnEntry* returns;    // ptr return method list

    } VehicleTblEntry;

    //  method to find vehicle type of a specific actor/role/method id
    static ipcVehicleType FindVT(const ipcIdent);

    //  method to find message argument component  type of a 
    //  specific actor/role/method id
    static typTypeTag FindArgType(const ipcIdent);

    //  method to find reply methods list
    static const ReturnEntry* FindReturns(const ipcIdent);

    // method to return role's id
    ipcIdent GetId() const { return id; }

protected:

    //  constructor used for derived classes
    ipcServer(const ipcIdent, const VehicleTblEntry*);

    //  Reply methods used by roles to reply to requests and envelpes
    int ReplyReq(const ipcIdent,        // actor/role/method message id 
        const void*,           // method message component argument
        typTypeTag);           // method component type

    int ReplyEnv(const ipcIdent,        // actor/role/method message id
        const void*,           // method message component argument
        typTypeTag);           // method component type

private:

    //  copy constructor and assignment not provided
    ipcServer(const ipcServer&);
    ipcServer& operator = (const ipcServer&);

    //  pure virtual method which when implemented by each role's 
    //  ServerBase class will invoke the correct server method given a
    //  method id.
    virtual int CallMemFunc(ipcIdent, const void*) = 0;

    //  Virtual method that can be redefined to implement processing by
    //  by a role prior to an actor starting the receive loop.  The actor's
    //  main loop will call each role's startup method prior to receive.
    //  The default behavior of startup is simply to return 1.  If 
    //  redefined the role can perform role specific processing prior to
    //  the actor issueing receive.  It should still return 1 however.
    virtual int StartUp();

    // Typedef for node entries.  Each actor will point to a list
    // of node enties for the various role servers it declares.  Each
    // role server will pass its id and vehicle table upon construction.
    struct VehicleTblNode
    {
        ipcIdent              id;
        const ipcServer* mythis;
        const VehicleTblEntry* tblent;
        VehicleTblNode* next;
    };

private:
    static VehicleTblNode* VTtbl;      //arr of node lists indxd by actor
    const ipcIdent id;                // 8, 2 role's id

};
#endif /*ipcServer_h*/