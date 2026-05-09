/* -*- mode: c++ -*- */
#ifndef mmgKKerSrvrBase_h
#define mmgKKerSrvrBase_h

#ifdef   InterfacePragma
#pragma  interface
#endif /*InterfacePragma*/


//
// Forward Declarations
//

class mmgKKerSrvrBase;

//
// Includes
//

// Begin local includes 
#include <mmgCKerBase.h>
#include <ipcServer.h>
#include <ipcIdent.h>

class mmgKKerSrvrBase
    :   protected mmgCKerBase_MessageMethods,
        protected mmgCKerBase_ReturnMethods,
        public ipcServer
{
public:

    // destructor (virtual)

    ~mmgKKerSrvrBase();

protected:

    // constructor used by inherited class - mmgG_ModeManagerRole - 
    // the role server.
    mmgKKerSrvrBase();

    virtual int BailoutReply(const  void*);

    virtual int ModeStateChangeReply(const  void*);

    virtual int CancelModeReply(const void*);

private:

    // copy and assignment not provided
    // explicitly not provided
    mmgKKerSrvrBase(const mmgKKerSrvrBase&);

    // explicitly not provided
    mmgKKerSrvrBase& operator=(const mmgKKerSrvrBase&);                                             
    
    // implement virtual CallMemFunc that is inherited from ipcServer
    // to use method table to invoke correct action method
    virtual int CallMemFunc(ipcIdent, const void*);

    // data members - mmgG_ModeManager's vehicle table and id
    static const ipcIdent myid;
    static const ipcServer::VehicleTblEntry myvt[]; // Server vehicle table
};

#endif /*mmgKKerSrvrBase_h*/