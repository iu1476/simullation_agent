/* -*- mode: c++ -*- */
#ifndef cmdKGuiClntBase_h
#define cmdKGuiClntBase_h

//
// Forward Declarations
//

class cmdKGuiClntBase;
class omuPrimTuple;
class cmdCMessageType;

//
// Includes
//

// Begin local includes 

#include <cmdCGuiBase.h>
#include <ipcIdent.h>
#include <ipcClient.h>


//
// Class definition - cmdKGuiClntBase
//


//  Clients are always derived from both the MessageMethods and ReturnMethods
//  virtual base classes.  MessageMethods are implemented as ipc send 
//  invocations.  ReturnMethods are left as pure virtuals to be defined by
//  the developer when defining the Client class.  In addition ClientBase 
//  derives from ipcClient which declares the pure virtual CallMemFunc a 
//  method used to invoke the appropriate ReturnMethod given an id.  This 
//  method is defined within the Clientbase class and uses the reply method 
//  table which contains method member pointers for ReturnMethods.

class cmdKGuiClntBase
    :   public cmdCGuiBase_MessageMethods,
        protected cmdCGuiBase_ReturnMethods,
        public ipcClient
{
public:
    static cmdKGuiClntBase* theClient;

    // destructor (virtual)

    ~cmdKGuiClntBase();


    //  implements methods that are the targets of sends inherited from 
    //  the cmdCGuiBase class as ipc sends to the role server

    virtual int  Milestone(const  void*);
    virtual int  MilestoneCount(const  void*);
    virtual int  MilestonePercent(const  void*);
    virtual int  MilestoneMessageType(const void*);
    virtual int  Landmark(const  void*);
    virtual int  HistoryLandmark(const  void*);
    virtual int  PrintSelected(const  void*);
    virtual int  Print(const  void*);
    virtual int  PrintToCli(const  void*);
    virtual int  PrintToMsgArea(const  void*);
    virtual int  LandmarkMessageType(const void*);
    virtual int  Warning(const  void*);
    virtual int  WarningMessageType(const void*);
    virtual int  FacilityMessage(const void*);
    virtual int  Verbose(const  void*);
    virtual int  Display(const  void*);
    virtual int  Shutdown(const  void*);
    virtual int  Start(const  void*);
    virtual int  Finish(const  void*);
    virtual int  Lock(const  void*);
    virtual int  Unlock(const  void*);
    virtual int  ShowStop(const  void*);
    virtual int  CheckTimer(const  void*);
    virtual int  HideStop(const  void*);
    virtual int  GetInput(const  void*);
    virtual int  GetInputs(const  void*);
    virtual int  GetWarningReply(const  void*);
    virtual int  LicenseWarning(const  void*);
    virtual int  ReportDepracated(const  void*);

protected:

    //  constructor used by inherited class - cmdKGuiClient

    cmdKGuiClntBase();

private:

    // private data members

    static const ipcClient::VehicleTblEntry* myvt;// client vehicle table

    //  The client id is not totally complete until it is combined with
    //  the id of the actor that is creating the client.  Therefore clients
    //  should not be created unless the actor context of the thread has been
    //  set.

    static const ipcIdent myid;                    // client id


    //  implement virtual CallMemFunc that is inherited from ipcClient
    //  to use reply method table to invoke correct reply method

    virtual int CallMemFunc(ipcIdent, const void*);

    // copy and assignment not provided

    cmdKGuiClntBase(const cmdKGuiClntBase&); // explicitly not provided

    cmdKGuiClntBase& operator=(const cmdKGuiClntBase&); // explicitly not provided


};

#endif /*cmdKGuiClntBase_h*/