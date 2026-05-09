/* -*- mode: c++ -*- */
#ifndef qryGKerClntBase_h
#define qryGKerClntBase_h

#ifdef   InterfacePragma
#pragma  interface
#endif /*InterfacePragma*/


//
// Forward Declarations
//

class qryGKerClntBase;

//
// Includes
//

// Begin local includes 

#include <qryCKerBase.h>
#include <ipcIdent.h>
#include <ipcClient.h>


//
// Class definition - qryGKerClntBase
//

//  Clients are always derived from both the MessageMethods and ReturnMethods
//  virtual base classes.  MessageMethods are implemented as ipc send 
//  invocations.  ReturnMethods are left as pure virtuals to be defined by
//  the developer when defining the Client class.  In addition ClientBase 
//  derives from ipcClient which declares the pure virtual CallMemFunc a 
//  method used to invoke the appropriate ReturnMethod given an id.  This 
//  method is defined within the Clientbase class and uses the reply method 
//  table which contains method member pointers for ReturnMethods.

class qryGKerClntBase
    :   public qryCKerBase_MessageMethods,
        protected qryCKerBase_ReturnMethods,
        private ipcClient
{
public:

    // destructor (virtual)

    ~qryGKerClntBase();


    //  implements methods that are the targets of sends inherited from 
    //  the qryCKerBase class as ipc sends to the role server

    virtual int QryRegisterPath(const void*);

    virtual int QryRegisterInclusive(const void*);

    virtual int QryUnRegisterPath(const void*);

    virtual int QryUnRegisterInclusivePath(const void*);

    virtual int QryAsynchRegister(const void*);

    virtual int QryRequest(const void*);

    virtual int MethodValue(const void*);

protected:

    //  constructor used by inherited class - qryGJobClient

    qryGKerClntBase();

private:

    // private data members

    static const ipcClient::VehicleTblEntry myvt[];// client vehicle table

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
    qryGKerClntBase(const qryGKerClntBase&);

    // explicitly not provided
    qryGKerClntBase& operator=(const qryGKerClntBase&);
};

#endif /*qryGKerClntBase_h*/