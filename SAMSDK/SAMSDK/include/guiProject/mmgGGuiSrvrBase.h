/* -*- mode: c++ -*- */
#ifndef mmgGGuiSrvrBase_h
#define mmgGGuiSrvrBase_h

//
// Forward Declarations
//

class mmgGGuiSrvrBase;

//
// Includes
//

// Begin local includes 

#include <mmgCGuiBase.h>
#include <ipcServer.h>
#include <ipcIdent.h>


// 
//Class definition - mmgGGuiSrvrBase
//

class mmgGGuiSrvrBase
    :   protected mmgCGuiBase_MessageMethods,
        protected mmgCGuiBase_ReturnMethods,
        public ipcServer
{
public:

    // destructor (virtual)

    ~mmgGGuiSrvrBase();

protected:

    //constructor used by inherited class - mmgGModeManagerRole -
    //the role server.

    mmgGGuiSrvrBase();

    //
    //  Implements reply methods to issue the reply via the ipc .
    //

private:

    // copy and assignment not provided
    // explicitly not provided
    mmgGGuiSrvrBase(const mmgGGuiSrvrBase&);

    // explicitly not provided
    mmgGGuiSrvrBase& operator=(const mmgGGuiSrvrBase&);

    //  implement virtual CallMemFunc that is inherited from ipcServer
    //  to use method table to invoke correct action method
    virtual int CallMemFunc(ipcIdent, const void*);

    // data members - mmgGModeManagerRoles's vehicle table and id
    static const ipcIdent myid;
    static const ipcServer::VehicleTblEntry myvt[]; // Server vehicle table

};

#endif /*mmgGGuiSrvrBase_h*/