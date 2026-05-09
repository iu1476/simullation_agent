/* -*- mode: c++ -*- */
#ifndef sesGGuiSrvrBase_h
#define sesGGuiSrvrBase_h

//
// Forward Declarations
//

class sesGGuiSrvrBase;

//
// Includes
//

// Begin local includes 

#include <sesCGuiBase.h>
#include <ipcServer.h>
#include <ipcIdent.h>


// 
//Class definition - sesGGuiSrvrBase
//

//  Servers are always derived from both the MessageMethods and ReturnMethods
//  virtual base classes.  RetunMethods are implemented as ipc reply
//  invocations.  MessageMethods are left as pure virtuals to be defined by
//  the role developer when defining the role server class.  In addition 
//  SrvrBase derives from ipcServer which declares the pure virtual 
//  CallMemFunc a method used to invoke the appropriate MessageMethod given an 
//  id.  This method is defined within the SrvrBase class and uses the method
//  tbl which contains method member pointers for 
//  sesCGuiBase_MessageMethods.

class sesGGuiSrvrBase
    :   protected sesCGuiBase_MessageMethods,
        protected sesCGuiBase_ReturnMethods,
        public ipcServer
{
public:

    // destructor (virtual)

    ~sesGGuiSrvrBase();

protected:

    // constructor used by inherited class - sesGSession - the role server.

    sesGGuiSrvrBase();

    //
    //  Implements reply methods to issue the reply via the ipc .
    //

private:

    // copy and assignment not provided

    // explicitly not provided
    sesGGuiSrvrBase(const sesGGuiSrvrBase&);                                             

    // explicitly not provided
    sesGGuiSrvrBase& operator=(const sesGGuiSrvrBase&);                                             
    
    //  implement virtual CallMemFunc that is inherited from ipcServer
    //  to use method table to invoke correct action method
    virtual int CallMemFunc(ipcIdent, const void*);

    // data members - sesGSession's vehicle table and id

    static const ipcIdent myid;
    static const ipcServer::VehicleTblEntry myvt[]; // Server vehicle table

};

#endif /*sesGGuiSrvrBase_h*/