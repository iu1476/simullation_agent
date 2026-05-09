/* -*- mode: c++ -*- */
#ifndef sesKGuiClntBase_h
#define sesKGuiClntBase_h

//
// Forward Declarations
//

class sesKGuiClntBase;

//
// Includes
//

// Begin local includes 

#include <sesCGuiBase.h>
#include <ipcIdent.h>
#include <ipcClient.h>


//
// Class definition - sesKGuiClntBase
//

//  Clients are always derived from both the MessageMethods and ReturnMethods
//  virtual base classes.  MessageMethods are implemented as ipc send 
//  invocations.  ReturnMethods are left as pure virtuals to be defined by
//  the developer when defining the Client class.  In addition ClientBase 
//  derives from ipc_Client which declares the pure virtual CallMemFunc a 
//  method used to invoke the appropriate ReturnMethod given an id.  This 
//  method is defined within the Clientbase class and uses the reply method 
//  table which contains method member pointers for ReturnMethods.

class sesKGuiClntBase
    :   public sesCGuiBase_MessageMethods,
        protected sesCGuiBase_ReturnMethods,
        private ipcClient
{
public:

    // destructor (virtual)
    ~sesKGuiClntBase();


    //  implements methods that are the targets of sends inherited from 
    //  the sesCGuiBase class as ipc sends to the role server
    virtual int RecNameChange(const  void*);

protected:

    //  constructor used by inherited class - sesKGuiClient
    sesKGuiClntBase();

private:

    // private data members

    static const ipcClient::VehicleTblEntry myvt[];// client vehicle table

    //  The client id is not totally complete until it is combined with
    //  the id of the actor that is creating the client.  Therefore clients
    //  should not be created unless the actor context of the thread has been
    //  set.
    static const ipcIdent myid;                    // client id


    //  implement virtual CallMemFunc that is inherited from ipc_Client
    //  to use reply method table to invoke correct reply method

    virtual int CallMemFunc(ipcIdent, const void*);

    // copy and assignment not provided
    // 
    // explicitly not provided
    sesKGuiClntBase(const sesKGuiClntBase&);

    // explicitly not provided
    sesKGuiClntBase& operator=(const sesKGuiClntBase&);
};

#endif /*sesKGuiClntBase_h*/