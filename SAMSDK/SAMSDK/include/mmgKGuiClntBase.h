/* -*- mode: c++ -*- */
#ifndef mmgKGuiClntBase_h
#define mmgKGuiClntBase_h
///////////////////////////////////////////////////////////////////////////////
//
// File Name: mmgKGuiClntBase.h
//
// Description:
//
//    This file contains the definitions of the mmgKGuiClntBase class. 
//    This file implements the action methods 
//    of the role (mmgCGuiBase_MessageMethods) as inter-process method 
//    invocations.  The ReturnMethods are left as pure virtuals to be 
//    implemented by the role developer when a mmgKGuiClntBase class is 
//    defined.
//
// Author: Shoshana Hartman
//


//
// Forward Declarations
//

class mmgKGuiClntBase;


//
// Includes
//

// Begin local includes
#include <mmgCGuiBase.h>
#include <ipcIdent.h>
#include <ipcClient.h>


//
// Class definition - mmgKGuiClntBase
//

//  Clients are always derived from both the MessageMethods and ReturnMethods
//  virtual base classes.  MessageMethods are implemented as ipc send 
//  invocations.  ReturnMethods are left as pure virtuals to be defined by
//  the developer when defining the Client class.  In addition ClientBase 
//  derives from ipc_Client which declares the pure virtual CallMemFunc a 
//  method used to invoke the appropriate ReturnMethod given an id.  This 
//  method is defined within the Clientbase class and uses the reply method 
//  table which contains method member pointers for ReturnMethods.

class mmgKGuiClntBase
    :   public mmgCGuiBase_MessageMethods,
        protected mmgCGuiBase_ReturnMethods,
        private ipcClient
{
public:

    // destructor (virtual)

    ~mmgKGuiClntBase();

    mmgKGuiClntBase();

    //      virtual int  RendererReady(const  void*) ;

    virtual int SetPromptEvent(const void*);
    virtual int EnableBackupEvent(const  void*);
    virtual int MethodInstalledEvent(const  void*);
    virtual int SetOptionBtnEvent(const  void*);
    virtual int MethodCanceledEvent(const  void*);
    virtual int ModeStateChangeEvent(const  void*);
    virtual int MethodSuspendEvent(const  void*);
    virtual int MethodResumeEvent(const  void*);
    virtual int ExceptionDetectedEvent(const void*);
    virtual int SetButtonStateEvent(const  void*);
    virtual int LockGuiEvent(const  void*);
    virtual int UnlockGuiEvent(const void*);
    virtual int CommitDataEvent(const  void*);
    virtual int MethodResetEvent(const  void*);
    virtual int EnableCancelEvent(const  void*);
    virtual int PickValuesEvent(const   void*);
    virtual int SetMB3InstallerEvent(const void*);
    virtual int SuspendMB3InstallerEvent(const void*);
    virtual int ResumeMB3InstallerEvent(const void*);
    virtual int SetMB3ContextEvent(const void*);
    virtual int CustomStepExceptionEvent(const   void*);

private:

    // private data members

    static const ipcClient::VehicleTblEntry* myvt;// client vehicle table

    //  The client id is not totally complete until it is combined with
    //  the id of the actor that is creating the client.  Therefore clients
    //  should not be created unless the actor context of the thread has been
    //  set.

    static const ipcIdent myid;                    // client id


    //  implement virtual CallMemFunc that is inherited from ipc_Client
    //  to use reply method table to invoke correct reply method
    virtual int CallMemFunc(ipcIdent, const void*);

    // copy and assignment not provided
    // explicitly not provided
    mmgKGuiClntBase(const mmgKGuiClntBase&);
    // explicitly not provided
    mmgKGuiClntBase& operator=(const mmgKGuiClntBase&);
};

#endif /*mmgKGuiClntBase_h*/
