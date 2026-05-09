/* -*- mode: c++ -*- */
#ifndef mdmKGuiClientBase_h
#define mdmKGuiClientBase_h

// Begin local includes

#include <mdmCGuiBase.h>
#include <ipcClient.h>
#include <ipcIdent.h>


// Class definition

class mdmKGuiClientBase
    :   public mdmCGuiBase_MessageMethods,
        protected mdmCGuiBase_ReturnMethods,
        private ipcClient
{
public:

    // Destructor.
    ~mdmKGuiClientBase();

    // Method for sending messages to the GUI.
    virtual int HandleRendererReady(const void*);

protected:

    // Constructor.
    mdmKGuiClientBase();

private:

    // Copy constructor and assignment operator without definitions.
    mdmKGuiClientBase(const mdmKGuiClientBase&);
    mdmKGuiClientBase& operator=(const mdmKGuiClientBase&);

    // Invokes the action method for the specified reply message (sent by the
    // GUI).
    int CallMemFunc(
        ipcIdent,                      // Message ID.
        const void*                    // Argument for the action method.
    );

    // Data members.
    static const ipcIdent m_id;                     // Client ID.
    static const ipcClient::VehicleTblEntry* m_vt;  // Client vehicle table.
};

#endif  // mdmKGuiClientBase_h