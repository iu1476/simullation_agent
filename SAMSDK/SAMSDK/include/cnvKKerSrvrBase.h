/* -*- mode: c++ -*- */
#ifndef cnvKKerSrvrBase_h
#define cnvKKerSrvrBase_h

#ifdef   InterfacePragma
#pragma  interface
#endif /*InterfacePragma*/


//
// Forward Declarations
//

class cnvKKerSrvrBase;

//
// Includes
//

// Begin local includes 

#include <cnvCKerBase.h>
#include <ipcServer.h>
#include <ipcIdent.h>

// 
//Class definition - cnvKKerSrvrBase
//

//  Servers are always derived from both the MessageMethods and ReturnMethods
//  virtual base classes.  RetunMethods are implemented as ipc reply
//  invocations.  MessageMethods are left as pure virtuals to be defined by
//  the role developer when defining the role server class.  In addition 
//  SrvrBase derives from ipcServer which declares the pure virtual 
//  CallMemFunc a method used to invoke the appropriate MessageMethod given an 
//  id.  This method is defined within the SrvrBase class and uses the method
//  tbl which contains method member pointers for 
//  cnvCKerBase_MessageMethods.

class cnvKKerSrvrBase
    :   protected cnvCKerBase_MessageMethods,
        protected cnvCKerBase_ReturnMethods,
        public ipcServer
{
public:

    // destructor (virtual)
    ~cnvKKerSrvrBase();

protected:

    //  constructor used by inherited class - cnvG_Canvas - the role server.
    cnvKKerSrvrBase();

    //
    //  Implements reply methods to issue the reply via the ipc .
    //


private:

    // copy and assignment not provided
    // explicitly not provided
    cnvKKerSrvrBase(const cnvKKerSrvrBase&);                                             

    // explicitly not provided
    cnvKKerSrvrBase& operator=(const cnvKKerSrvrBase&);                                            


    //  implement virtual CallMemFunc that is inherited from ipcServer
    //  to use method table to invoke correct action method
    virtual int CallMemFunc(ipcIdent, const void*);

    // data members - cnvG_Canvass's vehicle table and id
    static const ipcIdent myid;
    static const ipcServer::VehicleTblEntry myvt[]; // Server vehicle table
};

#endif /*cnvKKerSrvrBase_h*/