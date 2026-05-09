/* -*- mode: c++ -*- */
#ifndef cnvGGuiSrvrBase_h
#define cnvGGuiSrvrBase_h

//
// Forward Declarations
//

class cnvGGuiSrvrBase;

//
// Includes
//

// Begin local includes 

#include <cnvCGuiBase.h>
#include <ipcServer.h>
#include <ipcIdent.h>


// 
//Class definition - cnvGGuiSrvrBase
//

//  Servers are always derived from both the MessageMethods and ReturnMethods
//  virtual base classes.  RetunMethods are implemented as ipc reply
//  invocations.  MessageMethods are left as pure virtuals to be defined by
//  the role developer when defining the role server class.  In addition 
//  SrvrBase derives from ipcServer which declares the pure virtual 
//  CallMemFunc a method used to invoke the appropriate MessageMethod given an 
//  id.  This method is defined within the SrvrBase class and uses the method
//  tbl which contains method member pointers for 
//  cnvC_GuiBase_MessageMethods.

class cnvGGuiSrvrBase
    :   protected cnvCGuiBase_MessageMethods,
        protected cnvCGuiBase_ReturnMethods,
        public ipcServer
{
public:

    // destructor (virtual)

    ~cnvGGuiSrvrBase();

protected:

    //  constructor used by inherited class - cnvGCanvas - the role server.

    cnvGGuiSrvrBase();

    //
    //  Implements reply methods to issue the reply via the ipc .
    //

private:

    // copy and assignment not provided
    // 
    // explicitly not provided
    cnvGGuiSrvrBase(const cnvGGuiSrvrBase&);                                             

    // explicitly not provided
    cnvGGuiSrvrBase& operator=(const cnvGGuiSrvrBase&);

    //  implement virtual CallMemFunc that is inherited from ipcServer
    //  to use method table to invoke correct action method
    virtual int CallMemFunc(ipcIdent, const void*);

    // data members - cnvGCanvass's vehicle table and id

    static const ipcIdent myid;
    static const ipcServer::VehicleTblEntry myvt[]; // Server vehicle table

};

#endif /*cnvGGuiSrvrBase_h*/