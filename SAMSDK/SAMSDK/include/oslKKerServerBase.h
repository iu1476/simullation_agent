/* -*- mode: c++ -*- */
#ifndef oslKKerServerBase_h
#define oslKKerServerBase_h


// Begin local includes

#include <ipcServer.h>
#include <oslCKerBase.h>

#include <ipcIdent.h>


// Class definition

class oslKKerServerBase
    :   protected oslCKerBase_MessageMethods,
        protected oslCKerBase_ReturnMethods,
        public ipcServer
{
public:

    // Destructor.
    ~oslKKerServerBase();

protected:

    // Constructor.
    oslKKerServerBase();

private:

    // Copy constructor and assignment operator without definitions.
    oslKKerServerBase(const oslKKerServerBase&);
    oslKKerServerBase& operator=(const oslKKerServerBase&);

    // Invokes the action method for the specified message (sent by the GUI).
    int CallMemFunc(
        ipcIdent,                      // Message ID.
        const void*                    // Argument for the action method.
    );

    // Data members.
    static const ipcIdent m_id;                      // Server ID.
    static const ipcServer::VehicleTblEntry m_vt[];  // Server vehicle table.
};


#endif  // oslKKerServerBase_h