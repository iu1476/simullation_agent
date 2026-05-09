/* -*- mode: c++ -*- */
#ifndef qryKGuiClntBase_h
#define qryKGuiClntBase_h

#ifdef   InterfacePragma
#pragma  interface
#endif /*InterfacePragma*/

//
// Forward Declarations
//

class qryKGuiClntBase;

//
// Includes
//

// Begin local includes 

#include <qryCGuiBase.h>
#include <ipcIdent.h>
#include <ipcClient.h>


//
// Class definition - qryKGuiClntBase
//

//  Clients are always derived from both the MessageMethods and ReturnMethods
//  virtual base classes.  MessageMethods are implemented as ipc send 
//  invocations.  ReturnMethods are left as pure virtuals to be defined by
//  the developer when defining the Client class.  In addition ClientBase 
//  derives from ipcClient which declares the pure virtual CallMemFunc a 
//  method used to invoke the appropriate ReturnMethod given an id.  This 
//  method is defined within the Clientbase class and uses the reply method 
//  table which contains method member pointers for ReturnMethods.

class qryKGuiClntBase
    :   public qryCGuiBase_MessageMethods,
        protected qryCGuiBase_ReturnMethods,
        private ipcClient
{
public:

    // destructor (virtual)

    ~qryKGuiClntBase();


    //  implements methods that are the targets of sends inherited from 
    //  the qryCGuiBase class as ipc sends to the role server

    virtual int QryPathEvent(const void*);

    virtual int QryInclusivePathEvent(const void*);

    virtual int QryRegisterEvent(const void*);

    virtual int QryEvalStartEvent(const void*);

    virtual int QryEvalEndEvent(const void*);

protected:

    //  constructor used by inherited class - qryKGuiClient

    qryKGuiClntBase();

private:

    // private data members

    static const ipcClient::VehicleTblEntry* myvt;// client vehicle table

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
    qryKGuiClntBase(const qryKGuiClntBase&);

    // explicitly not provided
    qryKGuiClntBase& operator=(const qryKGuiClntBase&);


};

#endif /*qryKGuiClntBase_h*/