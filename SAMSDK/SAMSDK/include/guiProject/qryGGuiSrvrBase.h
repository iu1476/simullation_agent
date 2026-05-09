/* -*- mode: c++ -*- */
#ifndef qryGGuiSrvrBase_h
#define qryGGuiSrvrBase_h

#pragma warning (disable: 4584)

#ifdef   InterfacePragma
#pragma  interface
#endif /*InterfacePragma*/


//
// Forward Declarations
//

class qryGGuiSrvrBase;

//
// Includes
//

// Begin local includes 
#include <qryCGuiBase.h>
#include <ipcServer.h>
#include <ipcIdent.h>

// 
//Class definition - qryGGuiSrvrBase
//

//  Servers are always derived from both the MessageMethods and ReturnMethods
//  virtual base classes.  RetunMethods are implemented as ipc reply
//  invocations.  MessageMethods are left as pure virtuals to be defined by
//  the role developer when defining the role server class.  In addition 
//  SrvrBase derives from ipcServer which declares the pure virtual 
//  CallMemFunc a method used to invoke the appropriate MessageMethod given an 
//  id.  This method is defined within the SrvrBase class and uses the method
//  tbl which contains method member pointers for 
//  qryCGuiBase_MessageMethods.

class qryGGuiSrvrBase
    : public ipcServer,
    protected qryCGuiBase_MessageMethods,
    protected qryCGuiBase_ReturnMethods
{
public:

    // destructor (virtual)

    ~qryGGuiSrvrBase();

protected:

    // constructor used by inherited class - qryGQueryRegistrarRole - 
    // the role server.

    qryGGuiSrvrBase();

    //
    //  Implements reply methods to issue the reply via the ipc .
    //

private:

    // copy and assignment not provided

    // explicitly not provided
    qryGGuiSrvrBase(const qryGGuiSrvrBase&);

    // explicitly not provided
    qryGGuiSrvrBase& operator=(const qryGGuiSrvrBase&);                                             


    //  implement virtual CallMemFunc that is inherited from ipcServer
    //  to use method table to invoke correct action method
    virtual int CallMemFunc(ipcIdent, const void*);

    // data members - qryGJobManager's vehicle table and id

    static const ipcIdent myid;
    static const ipcServer::VehicleTblEntry myvt[]; // Server vehicle table

};

#endif /*qryGGuiSrvrBase_h*/