/* -*- mode: c++ -*- */
#ifndef sesGKerClntBase_h
#define sesGKerClntBase_h

//
// Forward Declarations
//

class sesGKerClntBase;

//
// Includes
//

// Begin local includes 

#include <sesCKerBase.h>
#include <ipcIdent.h>
#include <ipcClient.h>

class sesGKerClntBase
    :   public sesCKerBase_MessageMethods,
        protected sesCKerBase_ReturnMethods,
        private ipcClient
{
public:

    // destructor (virtual)
    ~sesGKerClntBase();


    //  implements methods that are the targets of sends inherited from 
    //  the sesCKerBase class as ipc sends to the role server

    virtual int QuitSession(const void*);

    virtual int SetReplayMode(const void*);

    virtual int SetReplayType(const void*);

    virtual int SetModelName(const void*);

protected:

    //  constructor used by inherited class - sesGJobClient

    sesGKerClntBase();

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
    sesGKerClntBase(const sesGKerClntBase&);                                            
    
    // explicitly not provided
    sesGKerClntBase& operator=(const sesGKerClntBase&);
};

#endif /*sesGKerClntBase_h*/
