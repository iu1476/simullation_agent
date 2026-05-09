/* -*- mode: c++ -*- */
#ifndef  mduKGuiClntBase_h
#define  mduKGuiClntBase_h

#ifdef   InterfacePragma
#pragma  interface
#endif /*InterfacePragma*/


//
// Forward Declarations
//

class mduKGuiClntBase;

//
// Includes
//

// Begin local includes 

#include <mduCGuiBase.h>
#include <ipcIdent.h>
#include <ipcClient.h>

//
// Class definition - mduKGuiClntBase
//

//  Clients are always derived from both the MessageMethods and ReturnMethods
//  virtual base classes.  MessageMethods are implemented as ipc send 
//  invocations.  ReturnMethods are left as pure virtuals to be defined by
//  the developer when defining the Client class.  In addition ClientBase 
//  derives from ipcClient which declares the pure virtual CallMemFunc a 
//  method used to invoke the appropriate ReturnMethod given an id.  This 
//  method is defined within the Clientbase class and uses the reply method 
//  table which contains method member pointers for ReturnMethods.

class mduKGuiClntBase
    :   public mduCGuiBase_MessageMethods,
        protected mduCGuiBase_ReturnMethods,
        private ipcClient
{
public:

    // destructor (virtual)

    ~mduKGuiClntBase();


    //  implements methods that are the targets of sends inherited from 
    //  the mduCGuiBase class as ipc sends to the role server

protected:

    //  constructor used by inherited class - mduKGuiClient

    mduKGuiClntBase();

private:

    // private data members

    static const ipcClient::VehicleTblEntry* myvt; // client vehicle table

    //  The client id is not totally complete until it is combined with
    //  the id of the actor that is creating the client.  Therefore clients
    //  should not be created unless the actor context of the thread has been
    //  set.

    static const ipcIdent myid;                    // client id


    //  implement virtual CallMemFunc that is inherited from ipcClient
    //  to use reply method table to invoke correct reply method

    virtual int CallMemFunc(ipcIdent, const void*);

    // copy and assignment not provided

    // explicitly not provided
    mduKGuiClntBase(const mduKGuiClntBase&);

    // explicitly not provided
    mduKGuiClntBase& operator=(const mduKGuiClntBase&);
};

#endif /*mduKGuiClntBase_h*/