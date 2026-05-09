/* -*- mode: c++ -*- */
#ifndef sesKKerSrvrBase_h
#define sesKKerSrvrBase_h


//
// Forward Declarations
//

class sesKKerSrvrBase;

//
// Includes
//

// Begin local includes 

#include <sesCKerBase.h>
#include <ipcServer.h>
#include <ipcIdent.h>

// 
//Class definition - sesKKerSrvrBase
//

//  Servers are always derived from both the MessageMethods and ReturnMethods
//  virtual base classes.  RetunMethods are implemented as ipc reply
//  invocations.  MessageMethods are left as pure virtuals to be defined by
//  the role developer when defining the role server class.  In addition 
//  SrvrBase derives from ipcServer which declares the pure virtual 
//  CallMemFunc a method used to invoke the appropriate MessageMethod given an 
//  id.  This method is defined within the SrvrBase class and uses the method
//  tbl which contains method member pointers for 
//  sesCKerBase_MessageMethods.

class sesKKerSrvrBase
    :   protected sesCKerBase_MessageMethods,
        protected sesCKerBase_ReturnMethods,
        public ipcServer
{
public:

    // destructor (virtual)

    ~sesKKerSrvrBase();

protected:

    // constructor used by inherited class - sesG_Session - the role server.

    sesKKerSrvrBase();

private:

    // copy and assignment not provided

    // explicitly not provided
    sesKKerSrvrBase(const sesKKerSrvrBase&);

    // explicitly not provided
    sesKKerSrvrBase& operator=(const sesKKerSrvrBase&);
    //  implement virtual CallMemFunc that is inherited from ipcServer
    //  to use method table to invoke correct action method

    virtual int CallMemFunc(ipcIdent, const void*);

    // data members - sesG_Session's vehicle table and id

    static const ipcIdent myid;
    static const ipcServer::VehicleTblEntry myvt[]; // Server vehicle table

};

#endif /*sesKKerSrvrBase_h*/