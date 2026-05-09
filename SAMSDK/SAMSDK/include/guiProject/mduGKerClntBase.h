/* -*- mode: c++ -*- */
#ifndef mduGKerClntBase_h
#define mduGKerClntBase_h

//
// Forward Declarations
//

class mduGKerClntBase;

//
// Includes
//

// Begin local includes 
#include <mduCKerBase.h>
#include <ipcIdent.h>
#include <ipcClient.h>

class mduGKerClntBase
    :   public mduCKerBase_MessageMethods,
        protected mduCKerBase_ReturnMethods,
        private ipcClient
{
public:

    // destructor (virtual)

    ~mduGKerClntBase();


    //  implements methods that are the targets of sends inherited from 
    //  the mduCKerBase class as ipc sends to the role server

protected:

    //  constructor used by inherited class - mduGJobClient

    mduGKerClntBase();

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
    mduGKerClntBase(const mduGKerClntBase&);
    mduGKerClntBase& operator=(const mduGKerClntBase&);
};

#endif /*mduGKerClntBase_h*/
