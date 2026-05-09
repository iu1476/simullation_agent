/* -*- mode: c++ -*- */
#ifndef qryKKerSrvrBase_h
#define qryKKerSrvrBase_h

#ifdef   InterfacePragma
#pragma  interface
#endif /*InterfacePragma*/

//
// Forward Declarations
//

class qryKKerSrvrBase;

//
// Includes
//

// Begin local includes 

#include <qryCKerBase.h>
#include <ipcServer.h>
#include <ipcIdent.h>

// 
//Class definition - qryKKerSrvrBase
//

//  Servers are always derived from both the MessageMethods and ReturnMethods
//  virtual base classes.  RetunMethods are implemented as ipc reply
//  invocations.  MessageMethods are left as pure virtuals to be defined by
//  the role developer when defining the role server class.  In addition 
//  SrvrBase derives from ipcServer which declares the pure virtual 
//  CallMemFunc a method used to invoke the appropriate MessageMethod given an 
//  id.  This method is defined within the SrvrBase class and uses the method
//  tbl which contains method member pointers for 
//  qryCKerBase_MessageMethods.

class qryKKerSrvrBase
    :   protected qryCKerBase_MessageMethods,
        protected qryCKerBase_ReturnMethods,
        public ipcServer
{
public:

    // destructor (virtual)

    ~qryKKerSrvrBase();

protected:

    // constructor used by inherited class - qryG_JobManager - the role server.

    qryKKerSrvrBase();

    //
    //  Implements reply methods to issue the reply via the ipc .
    //

    virtual int QryRequestReply(const void*);

    virtual int MethodValueReply(const void*);

private:

    // copy and assignment not provided

    // explicitly not provided
    qryKKerSrvrBase(const qryKKerSrvrBase&);

    // explicitly not provided
    qryKKerSrvrBase& operator=(const qryKKerSrvrBase&); 

    //  implement virtual CallMemFunc that is inherited from ipcServer
    //  to use method table to invoke correct action method
    virtual int CallMemFunc(ipcIdent, const void*);

    // data members - qryG_JobManager's vehicle table and id

    static const ipcIdent myid;
    static const ipcServer::VehicleTblEntry myvt[]; // Server vehicle table

};

#endif /*qryKKerSrvrBase_h*/