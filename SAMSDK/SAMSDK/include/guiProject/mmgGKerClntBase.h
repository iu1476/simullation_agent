/* -*- mode: c++ -*- */

#ifndef mmgGKerClntBase_h
#define mmgGKerClntBase_h

#ifdef   InterfacePragma
#pragma  interface
#endif /*InterfacePragma*/


//
// Forward Declarations
//

class mmgGKerClntBase;

//
// Includes
//

// Begin local includes 

#include <mmgCKerBase.h>
#include <ipcIdent.h>
#include <ipcClient.h>

class mmgGKerClntBase
    :   public mmgCKerBase_MessageMethods,
        protected mmgCKerBase_ReturnMethods,
        private ipcClient
{
public:

    // destructor (virtual)
    ~mmgGKerClntBase();

    // virtual int MmgRendererReady(const void *);

    //
    // Mode interface.
    //
    virtual int InstallMode(const void*);
    virtual int CancelMode(const void*);
    virtual int ModeStateChange(const void*);
    virtual int StepStateChange(const void*);
    // virtual int DirectManipulation( const void* );
    virtual int OptionCB(const void*);
    virtual int CheckBailout(const void*);
    virtual int BgColor(const void*);
    virtual int ExecutePickStep(const void*);
    virtual int ExecuteLoopPickStep(const void*);
    virtual int ExecuteOrderedPickStep(const void*);
    virtual int ReexecutePickStep(const void*);
    virtual int ClearPickStack(const void*);
    virtual int EndPicking(const void*);
    virtual int SuspendPickStep(const void*);
    virtual int ResumePickStep(const void*);
    virtual int CancelPickStep(const void*);

    virtual int ExecuteSketchStep(const void*);
    virtual int SuspendSketchStep(const void*);
    virtual int ResumeSketchStep(const void*);
    virtual int CancelSketchStep(const void*);
    virtual int ClearSketchStack(const void*);
    virtual int EndSketching(const void*);
    virtual int DeactivateSketching(const void*);

protected:

    //  constructor used by inherited class - mmgGJobClient

    mmgGKerClntBase();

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
    mmgGKerClntBase(const mmgGKerClntBase&);

    // explicitly not provided
    mmgGKerClntBase& operator=(const mmgGKerClntBase&);
};

#endif /*mmgGKerClntBase_h*/
