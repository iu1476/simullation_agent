/* -*- mode: c++ -*- */

#ifndef cmdGKerClntBase_h
#define cmdGKerClntBase_h

#pragma warning (disable: 4584)

//
// Forward Declarations
//

class cmdGKerClntBase;

//
// Includes
//

// Begin local includes 
#include <cmdCKerBase.h>
#include <ipcIdent.h>
#include <ipcClient.h>
#include <QString>


//
// Class definition - cmdGKerClntBase
//

//  Clients are always derived from both the MessageMethods and ReturnMethods
//  virtual base classes.  MessageMethods are implemented as ipc send 
//  invocations.  ReturnMethods are left as pure virtuals to be defined by
//  the developer when defining the Client class.  In addition ClientBase 
//  derives from ipcClient which declares the pure virtual CallMemFunc a 
//  method used to invoke the appropriate ReturnMethod given an id.  This 
//  method is defined within the Clientbase class and uses the reply method 
//  table which contains method member pointers for ReturnMethods.

class cmdGKerClntBase
    :   public cmdCKerBase_MessageMethods,
        protected cmdCKerBase_ReturnMethods,
        private ipcClient
{
public:

    // destructor (virtual)

    ~cmdGKerClntBase();


    //  implements methods that are the targets of sends inherited from 
    //  the cmdCKerBase class as ipc sends to the role server

    virtual int SendCommand(const  void*);

    virtual int EvalCommand(const  void*);

    virtual int SendCliCommand(const  void*);

    virtual int SendMultiLineCommand(const  void*);

    virtual int SetTrigger(const  void*);

    virtual int SoftInterrupt(const  void*);

    virtual int DeleteMacro(const void*);

    virtual int StartRecordingMacro(const void*);

    virtual int StopRecordingMacro(const void*);

    virtual int RunMacro(const void*);

    virtual int GetMacroList(const  void*);

    virtual int InputValue(const  void*);

    virtual int InputValues(const  void*);

    virtual int StopValue(const  void*);

    virtual int WarningReplyValue(const void*);

    virtual int LicenseReplyValue(const void*);

    virtual int GuiTestActive(const  void*);

protected:

    //  constructor used by deriveded nested class - cmdGKerClient

    cmdGKerClntBase();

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
    cmdGKerClntBase(const cmdGKerClntBase&);

    // explicitly not provided
    cmdGKerClntBase& operator=(const cmdGKerClntBase&);
};

#endif /*cmdGKerClntBase_h*/
