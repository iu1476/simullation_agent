/* -*- mode: c++ -*- */
#ifndef mdmGKerClientBase_h
#define mdmGKerClientBase_h


// Begin local includes

#include <mdmCKerBase.h>
#include <ipcClient.h>

#include <ipcIdent.h>


// Class definitions

class mdmGKerClientBase
    :   public mdmCKerBase_MessageMethods,
        protected mdmCKerBase_ReturnMethods,
        private ipcClient
{
public:

    // Destructor.
    ~mdmGKerClientBase();

    // Methods for sending messages to the Kernel.
    virtual int HandleMmgRendererReady(const void*);
    virtual int HandleDirectManipulation(const void*);
    virtual int HandleDirectManipulationRequest(const void*);

protected:

    // Constructor.
    mdmGKerClientBase();

private:

    // Copy constructor and assignment operator without definitions.
    mdmGKerClientBase(const mdmGKerClientBase&);
    mdmGKerClientBase& operator=(const mdmGKerClientBase&);

    // Invokes the action method for the specified reply message (sent by the
    // Kernel).
    int CallMemFunc(
        ipcIdent,                      // Message ID.
        const void*                    // Argument for the action method.
    );

    // Data members.
    static const ipcIdent m_id;                      // Client ID.
    static const ipcClient::VehicleTblEntry m_vt[];  // Client vehicle table.
};


#endif  // mdmGKerClientBase_h