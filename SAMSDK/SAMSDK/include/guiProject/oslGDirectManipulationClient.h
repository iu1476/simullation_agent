/* -*- mode: c++ -*- */
#ifndef oslGDirectManipulationClient_h
#define oslGDirectManipulationClient_h


// Begin local includes

#include <mdmGDirectManipulationClient.h>
#include <mdmGManipulatorEventHandler.h>


// Forward declarations

class mdmCCrossingInfo;
class mdmCMouseInfo;
class omuPrimTuple;


// Class definition

class oslGDirectManipulationClient :
    public mdmGManipulatorEventHandler,
    public mdmGDirectManipulationClient
{
public:

    // Constructor.
    oslGDirectManipulationClient(
        bool = true                 // true to handle events for all viewports.
    );

    // Destructor.
    ~oslGDirectManipulationClient();

    // Returns the direct manipulation client ID.
    virtual int GetId() = 0;

    // Returns true if events from all viewports will be handled; returns false
    // if only events from the current viewport will be handled.
    bool CanHandleAllViewports() const { return m_forAllViewports; }

    // Methods for sending an asynchronous direct manipulation message to the
    // receiver in the Kernel.
    void SendDirectManipInfo(
        int,                        // ID of receiver's method to be called.
        const mdmCMouseInfo&      // Mouse information.
    );
    void SendDirectManipInfo(
        int,                        // ID of receiver's method to be called.
        const mdmCMouseInfo&,     // Mouse information.
        const omuPrimTuple&       // Custom data.
    );

    // Methods for sending a synchronous direct manipulation message to the
    // receiver in the Kernel.  The methods return true if the sent information
    // is used by the Kernel.
    bool SendSyncDirectManipInfo(
        int,                        // ID of receiver's method to be called.
        const mdmCMouseInfo&      // Mouse information.
    );
    bool SendSyncDirectManipInfo(
        int,                        // ID of receiver's method to be called.
        const mdmCMouseInfo&,     // Mouse information.
        const omuPrimTuple&       // Custom data.
    );

    // Handles the reply sent by the Kernel responding to a synchronous direct
    // manipulation message.
    virtual void DirectManipulationReply(
        bool,                       // true if the sent information was used.
        const omuPrimTuple*       // Custom data.
    );

protected:

    // Data members.
    bool m_forAllViewports;         // 24 true to handle events for all viewports; false to handle events for the current viewport only.
};


#endif  // #ifdef oslGDirectManipulationClient_h