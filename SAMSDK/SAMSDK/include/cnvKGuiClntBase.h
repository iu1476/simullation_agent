/* -*- mode: c++ -*- */

#ifndef  cnvKGuiClntBase_h
#define  cnvKGuiClntBase_h

#ifdef   InterfacePragma
#pragma  interface
#endif /*InterfacePragma*/


//
// Forward Declarations
//

class cnvKGuiClntBase;

//
// Includes
//

// Begin local includes 

#include <cnvCGuiBase.h>
#include <ipcIdent.h>
#include <ipcClient.h>

class cnvKGuiClntBase
    : public cnvCGuiBase_MessageMethods,
    protected cnvCGuiBase_ReturnMethods,
    private ipcClient
{
public:

    // destructor (virtual)

    ~cnvKGuiClntBase();


    //  implements methods that are the targets of sends inherited from 
    //  the cnvCGuiBase class as ipc sends to the role server

    virtual int CreateView(const void*);
    virtual int MovePost(const void*);
    virtual int ResizePost(const void*);
    virtual int ReconfigPost(const void*);
    virtual int DeletePost(const void*);
    virtual int RaisePost(const void*);
    virtual int LowerPost(const void*);
    virtual int CurrentView(const void*);
    virtual int PostAttrChange(const void*);
    virtual int ChangeDefAttr(const void*);
    virtual int CreateText(const void*);
    virtual int CreateArrow(const void*);
    virtual int MaximizeViewport(const void*);
    virtual int MinimizeViewport(const void*);
    virtual int RestoreViewport(const void*);
    virtual int SetIconOrigin(const void*);
    virtual int SetRestoredConfig(const void*);

protected:

    //  constructor used by inherited class - cnvKGuiClient

    cnvKGuiClntBase();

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

    virtual int
        CallMemFunc(
            ipcIdent,
            const void*
        );

    // copy and assignment not provided

    cnvKGuiClntBase(
        const cnvKGuiClntBase&
    );                                            // explicitly not provided

    cnvKGuiClntBase&
        operator = (
            const cnvKGuiClntBase&
            );                                            // explicitly not provided


};

#endif /*cnvKGuiClntBase_h*/