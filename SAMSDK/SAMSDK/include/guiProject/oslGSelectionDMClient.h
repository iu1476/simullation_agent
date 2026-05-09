/* -*- mode: c++ -*- */
#ifndef oslGSelectionDMClient_h
#define oslGSelectionDMClient_h


// Begin local includes

#include <oslGDirectManipulationClient.h>


// Forward declarations

class mdmCCrossingInfo;
class mdmCMouseInfo;


// Class definition

class oslGSelectionDMClient : public oslGDirectManipulationClient
{
public:

    // Constructor.
    oslGSelectionDMClient() : oslGDirectManipulationClient(false) {}

    // Destructor.
    ~oslGSelectionDMClient();

    // Returns the receiver ID for direct manipulations for object-action
    // selection.
    virtual int GetId();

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
};


#endif  // #ifdef oslGSelectionDMClient_h