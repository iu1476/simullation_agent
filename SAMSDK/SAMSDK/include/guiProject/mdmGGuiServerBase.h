/* -*- mode: c++ -*- */
#ifndef mdmGGuiServerBase_h
#define mdmGGuiServerBase_h


// Begin local includes

#include <ipcIdent.h>
#include <ipcServer.h>
#include <mdmCGuiBase.h>

// Class definitions

class mdmGGuiServerBase
    :   public ipcServer,
        protected mdmCGuiBase_MessageMethods,
        protected mdmCGuiBase_ReturnMethods
{
public:

    // Destructor.
    ~mdmGGuiServerBase();

protected:

    // Constructor.
    mdmGGuiServerBase();

private:

    // Copy constructor and assignment operator without definitions.
    mdmGGuiServerBase(const mdmGGuiServerBase&);
    mdmGGuiServerBase& operator=(const mdmGGuiServerBase&);

    // Invokes the action method for the specified message (sent by the Kernel).
    int CallMemFunc(
        ipcIdent,                      // Message ID.
        const void*                    // Argument for the action method.
    );

    // Data members.
    static const ipcIdent m_id;                      // Server ID.
    static const ipcServer::VehicleTblEntry m_vt[];  // Server vehicle table.
};


#endif  // mdmGGuiServerBase_h