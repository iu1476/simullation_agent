/* -*- mode: c++ -*- */
#ifndef oslGGuiServerBase_h
#define oslGGuiServerBase_h


// Begin local includes

#include <ipcServer.h>
#include <ipcIdent.h>
#include <oslCGuiBase.h>


// Class definitions

class oslGGuiServerBase
    :   public ipcServer,
        protected oslCGuiBase_MessageMethods,
        protected oslCGuiBase_ReturnMethods
{
public:

    // Destructor.
    ~oslGGuiServerBase();

protected:

    // Constructor.
    oslGGuiServerBase();

private:

    // Copy constructor and assignment operator without definitions.
    oslGGuiServerBase(const oslGGuiServerBase&);
    oslGGuiServerBase& operator=(const oslGGuiServerBase&);

    // Invokes the action method for the specified message (sent by the Kernel).
    int CallMemFunc(
        ipcIdent,                      // Message ID.
        const void*                    // Argument for the action method.
    );

    // Data members.
    static const ipcIdent m_id;                      // Server ID.
    static const ipcServer::VehicleTblEntry m_vt[];  // Server vehicle table.
};


#endif  // oslGGuiServerBase_h