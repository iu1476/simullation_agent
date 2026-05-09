/* -*- mode: c++ -*- */
#ifndef mdKKerSrvrBase_h
#define cmdKKerSrvrBase_h

#ifdef InterfacePragma
#pragma  interface
#endif /*InterfacePragma*/


//
// Forward Declarations
//

class cmdKKerSrvrBase;


//
// Includes
//

// Begin local includes 

#include <cmdCKerBase.h>
#include <ipcServer.h>
#include <ipcIdent.h>
#include <cowListString.h>

// 
//Class definition - cmdKKerSrvrBase
//

//  Servers are always derived from both the MessageMethods and ReturnMethods
//  virtual base classes.  RetunMethods are implemented as ipc reply
//  invocations.  MessageMethods are left as pure virtuals to be defined by
//  the role developer when defining the role server class.  In addition 
//  SrvrBase derives from ipcServer which declares the pure virtual 
//  CallMemFunc a method used to invoke the appropriate MessageMethod given an 
//  id.  This method is defined within the SrvrBase class and uses the method
//  tbl which contains method member pointers for 
//  cmdCKerBase_MessageMethods.

class cmdKKerSrvrBase
    :   public ipcServer,
        protected cmdCKerBase_MessageMethods,
        protected cmdCKerBase_ReturnMethods
{
public:

    // destructor (virtual)

    ~cmdKKerSrvrBase();

protected:

    // constructor used by inherited class - cmdG_CommandDeliveryRole - 
    // the role server.

    cmdKKerSrvrBase();

    //
    //  Implements reply methods to issue the reply via the ipc .
    //

    virtual int CommandReply(const void*);
    virtual int EvalCommandReply(const void*);
    virtual int MultiLineCommandReply(const void*);
    virtual int SetTriggerReply(const void*);
    virtual int DeleteMacroReply(const void*);
    virtual int StartRecordingMacroReply(const void*);
    virtual int StopRecordingMacroReply(const void*);
    virtual int RunMacroReply(const void*);
    virtual int GetMacroListReply(const  void*);

private:

    // copy and assignment not provided

    cmdKKerSrvrBase(const cmdKKerSrvrBase&); // explicitly not provided

    // explicitly not provided
    cmdKKerSrvrBase& operator=(const cmdKKerSrvrBase&);
    
    //  implement virtual CallMemFunc that is inherited from ipcServer
    //  to use method table to invoke correct action method

    virtual int CallMemFunc(ipcIdent, const void*);

    // data members - cmdG_CommandDeliveryRole's vehicle table and id

    static const ipcIdent myid;
    static const ipcServer::VehicleTblEntry myvt[]; // Server vehicle table

};

#endif /*cmdKKerSrvrBase_h*/