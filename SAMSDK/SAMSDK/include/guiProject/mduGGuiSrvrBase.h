/* -*- mode: c++ -*- */
#ifndef mduGGuiSrvrBase_h
#define mduGGuiSrvrBase_h

#ifdef   InterfacePragma
#pragma  interface
#endif /*InterfacePragma*/


//
// Forward Declarations
//

class mduGGuiSrvrBase;

//
// Includes
//

// Begin local includes 
#include <mduCGuiBase.h>
#include <ipcServer.h>
#include <ipcIdent.h>


// 
//Class definition - mduGGuiSrvrBase
//

//  Servers are always derived from both the MessageMethods and ReturnMethods
//  virtual base classes.  RetunMethods are implemented as ipc reply
//  invocations.  MessageMethods are left as pure virtuals to be defined by
//  the role developer when defining the role server class.  In addition 
//  SrvrBase derives from ipcServer which declares the pure virtual 
//  CallMemFunc a method used to invoke the appropriate MessageMethod given an 
//  id.  This method is defined within the SrvrBase class and uses the method
//  tbl which contains method member pointers for 
//  mduCGuiBase_MessageMethods.

class mduGGuiSrvrBase
    :   public ipcServer,
        protected mduCGuiBase_MessageMethods,
        protected mduCGuiBase_ReturnMethods

{
public:

    // destructor (virtual)

    ~mduGGuiSrvrBase();

protected:

    //constructor used by inherited class - mduGModuleManage -the role server.

    mduGGuiSrvrBase();

    //
    //  Implements reply methods to issue the reply via the ipc .
    //

private:

    // copy and assignment not provided
    mduGGuiSrvrBase(const mduGGuiSrvrBase&);
    mduGGuiSrvrBase& operator = (const mduGGuiSrvrBase&);
    
    //  implement virtual CallMemFunc that is inherited from ipcServer
    //  to use method table to invoke correct action method

    virtual int CallMemFunc(ipcIdent, const void*);

    // data members - mduGModuleManager's vehicle table and id

    static const ipcIdent myid;
    static const ipcServer::VehicleTblEntry myvt[]; // Server vehicle table

};

#endif /*mduGGuiSrvrBase_h*/