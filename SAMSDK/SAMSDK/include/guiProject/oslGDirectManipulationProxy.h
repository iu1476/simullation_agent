/* -*- mode: c++ -*- */
#ifndef oslGDirectManipulationProxy_h
#define oslGDirectManipulationProxy_h


// Begin Local Includes

#include <mdmGDirectManipulationClient.h>
#include <mdmGManipulatorEventHandler.h>


// Forward declarations

class mdmCDirectManipInfo;
class oslGDirectManipulationClient;
class oslGSelectionManagerRole;


// Class definition

class oslGDirectManipulationProxy :
    public mdmGManipulatorEventHandler,
    public mdmGDirectManipulationClient
{
public:

    // Constructor.
    oslGDirectManipulationProxy(oslGSelectionManagerRole&);

    // Destructor.
    ~oslGDirectManipulationProxy();

    // Sends an asynchronous direct manipulation message to the Kernel.
    void SendDirectManipInfo(
        const mdmCDirectManipInfo&  // Direct manipulation information.
    );

    // Sends a synchronous direct manipulation message to the Kernel; returns
    // true if the sent information is used by the Kernel.
    bool SendSyncDirectManipInfo(
        const mdmCDirectManipInfo&  // Direct manipulation information.
    );

    // Methods for handling various types of mouse events.  Each method returns
    // true if the event is handled and should not be passed to the next event
    // handler.
    virtual bool HandleArmEvent(const mdmCMouseInfo&);
    virtual bool HandleClickEvent(const mdmCMouseInfo&);
    virtual bool HandleCrossingEvent(const mdmCCrossingInfo&);
    virtual bool HandleDoubleClickEvent(const mdmCMouseInfo&);
    virtual bool HandleDragEvent(const mdmCMouseInfo&);
    virtual bool HandleMotionEvent(const mdmCMouseInfo&);

    // Handles the reply sent by the Kernel responding to a synchronous direct
    // manipulation message.
    virtual void DirectManipulationReply(
        bool,                         // true if the sent information was used.
        const omuPrimTuple*         // Custom data.
    );

private:

    // Data members.
    oslGSelectionManagerRole& m_selectionMgr; // 24, 3
    int m_reqClientId; // 32, 8
    oslGDirectManipulationClient* m_dragClient; // 40, 5
    bool m_dmInfoUsed; // 48
};


#endif  // #ifdef oslGDirectManipulationProxy_h
