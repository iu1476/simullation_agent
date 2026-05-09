/* -*- mode: c++ -*- */
#ifndef  mduKKerSrvrBase_h
#define  mduKKerSrvrBase_h

#ifdef   InterfacePragma
#pragma  interface
#endif /*InterfacePragma*/

//
// Forward Declarations
//

class mduKKerSrvrBase;

//
// Includes
//

// Begin local includes 

#include <mduCKerBase.h>
#include <ipcServer.h>
#include <ipcIdent.h>

// 
//Class definition - mduKKerSrvrBase
//

//  Servers are always derived from both the MessageMethods and ReturnMethods
//  virtual base classes.  RetunMethods are implemented as ipc reply
//  invocations.  MessageMethods are left as pure virtuals to be defined by
//  the role developer when defining the role server class.  In addition 
//  SrvrBase derives from ipcServer which declares the pure virtual 
//  CallMemFunc a method used to invoke the appropriate MessageMethod given an 
//  id.  This method is defined within the SrvrBase class and uses the method
//  tbl which contains method member pointers for 
//  mduCKerBase_MessageMethods.

class mduKKerSrvrBase
    :   public ipcServer,
        protected mduCKerBase_MessageMethods,
        protected mduCKerBase_ReturnMethods

{
public:

    // destructor (virtual)

    ~mduKKerSrvrBase();

protected:

    //constructor used by inherited class - mduG_ModuleManager-the role server.

    mduKKerSrvrBase();

    //
    //  Implements reply methods to issue the reply via the ipc .
    //

private:

    // copy and assignment not provided

    // explicitly not provided
    mduKKerSrvrBase(const mduKKerSrvrBase&);

    // explicitly not provided
    mduKKerSrvrBase& operator=(const mduKKerSrvrBase&);


            //  implement virtual CallMemFunc that is inherited from ipcServer
            //  to use method table to invoke correct action method

    virtual int CallMemFunc(ipcIdent, const void*);

    // data members - mduG_ModuleManager's vehicle table and id

    static const ipcIdent myid;
    static const ipcServer::VehicleTblEntry myvt[]; // Server vehicle table

};

#endif /*mduKKerSrvrBase_h*/