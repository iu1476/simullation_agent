/* -*- mode: c++ -*- */
#ifndef cmdGGuiSrvrBase_h
#define cmdGGuiSrvrBase_h

#pragma warning (disable: 4584)

//
// Forward Declarations
//

class cmdGGuiSrvrBase;

//
// Includes
//

// Begin local includes 
#include <cmdCGuiBase.h>
#include <ipcServer.h>
#include <ipcIdent.h>


// 
//Class definition - cmdGGuiSrvrBase
//

//  Servers are always derived from both the MessageMethods and ReturnMethods
//  virtual base classes.  RetunMethods are implemented as ipc reply
//  invocations.  MessageMethods are left as pure virtuals to be defined by
//  the role developer when defining the role server class.  In addition 
//  SrvrBase derives from ipcServer which declares the pure virtual 
//  CallMemFunc a method used to invoke the appropriate MessageMethod given an 
//  id.  This method is defined within the SrvrBase class and uses the method
//  tbl which contains method member pointers for cmdC_GuiBase_MessageMethods.

class cmdGGuiSrvrBase :
    protected cmdCGuiBase_MessageMethods,
    protected cmdCGuiBase_ReturnMethods,
    public ipcServer
{
public:

    // destructor (virtual)

    ~cmdGGuiSrvrBase();

protected:

    //constructor used by inherited class - cmdGCommandDeliveryRole -
    //the role server.

    cmdGGuiSrvrBase();

private:

    // copy and assignment not provided

    cmdGGuiSrvrBase(const cmdGGuiSrvrBase&); // explicitly not provided

    cmdGGuiSrvrBase& operator = (const cmdGGuiSrvrBase&);
    //  implement virtual CallMemFunc that is inherited from ipcServer
    //  to use method table to invoke correct action method

    virtual int CallMemFunc(ipcIdent, const void*);
    // data members - cmdGCommandDeliveryRoles's vehicle table and id

    static const ipcIdent myid;
    static const ipcServer::VehicleTblEntry myvt[]; // Server vehicle table

};

#endif /*cmdGGuiSrvrBase_h*/