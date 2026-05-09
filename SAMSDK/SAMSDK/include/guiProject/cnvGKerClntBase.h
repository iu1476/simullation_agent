/* -*- mode: c++ -*- */
#ifndef cnvGKerClntBase_h
#define cnvGKerClntBase_h

#ifdef   InterfacePragma
#pragma  interface
#endif /*InterfacePragma*/


//
// Forward Declarations
//

class cnvGKerClntBase;

//
// Includes
//

// Begin local includes 

#include <cnvCKerBase.h>
#include <ipcIdent.h>
#include <ipcClient.h>


//
// Class definition - cnvGKerClntBase
//

//  Clients are always derived from both the MessageMethods and ReturnMethods
//  virtual base classes.  MessageMethods are implemented as ipc send 
//  invocations.  ReturnMethods are left as pure virtuals to be defined by
//  the developer when defining the Client class.  In addition ClientBase 
//  derives from ipcClient which declares the pure virtual CallMemFunc a 
//  method used to invoke the appropriate ReturnMethod given an id.  This 
//  method is defined within the Clientbase class and uses the reply method 
//  table which contains method member pointers for CanvasBase_ReturnMethods.

class cnvGKerClntBase
    :   public cnvCKerBase_MessageMethods,
        protected cnvCKerBase_ReturnMethods,
        private ipcClient
{
public:

    // destructor (virtual)

    ~cnvGKerClntBase();


    //  implements methods that are the targets of sends inherited from 
    //  the cnvCKerBase class as ipc sends to the role server

    virtual int CreateConfig(const void*);
    virtual int DeleteConfig(const void*);
    virtual int ExposeViewport(const void*);
    virtual int ExposeOverlay(const void*);
    virtual int ModifyConfig(const void*);
    virtual int SetViewId(const void*);
    virtual int MaximizeGeometry(const void*);
    virtual int MinimizeGeometry(const void*);
    virtual int CreateInitialView(const void*);
    virtual int ClipboardCopy(const void*);
    virtual int SpacewareEvent(const void*);
    virtual int PrintScreen();
    
protected:

    //  constructor used by inherited class - cnvGJobClient

    cnvGKerClntBase();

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
    cnvGKerClntBase(const cnvGKerClntBase&);

    // explicitly not provided
    cnvGKerClntBase& operator=(const cnvGKerClntBase&);
};

#endif /*cnvGKerClntBase_h*/