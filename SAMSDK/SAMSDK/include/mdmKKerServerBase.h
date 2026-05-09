/* -*- mode: c++ -*- */
#ifndef mdmKKerServerBase_h
#define mdmKKerServerBase_h

// Begin local includes

#include <ipcServer.h>
#include <mdmCKerBase.h>

#include <ipcIdent.h>


// Forward declarations

class nexException;


// Class definition

class mdmKKerServerBase
    :   public ipcServer,
        protected mdmCKerBase_MessageMethods,
        protected mdmCKerBase_ReturnMethods
{
public:

    // Destructor.
    ~mdmKKerServerBase();

protected:

    // Constructor.
    mdmKKerServerBase();

    // Handles the exception thrown during actions performed for a message sent
    // by the GUI.
    virtual void handleException(
        ipcIdent,                      // Message ID.
        const nexException&           // Exception.
    );

    // Method for handling reply messages sent to the GUI.
    virtual int HandleDirectManipulationReply(const void*);

private:

    // Copy constructor and assignment operator without definitions.
    mdmKKerServerBase(const mdmKKerServerBase&);
    mdmKKerServerBase& operator=(const mdmKKerServerBase&);

    // Invokes the action method for the specified message (sent by the GUI).
    int CallMemFunc(
        ipcIdent,                      // Message ID.
        const void*                    // Argument for the action method.
    );

    // Data members.
    static const ipcIdent m_id;                      // Server ID.
    static const ipcServer::VehicleTblEntry m_vt[];  // Server vehicle table.
};

#endif  // mdmKKerServerBase_h