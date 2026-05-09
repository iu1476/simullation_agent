/* -*- mode: c++ -*- */
#ifndef mdmGManipulatorEventHandler_h
#define mdmGManipulatorEventHandler_h

// Begin local includes

// Forward declarations

class mdmCCrossingInfo;
class mdmCMouseInfo;


// Class definition

class mdmGManipulatorEventHandler
{
public:

    // Constructor.
    mdmGManipulatorEventHandler() {}

    // Destructor.
    virtual ~mdmGManipulatorEventHandler();

    // Methods for handling various types of mouse events.  Each method returns
    // true if the event is handled and should not be passed to the next event
    // handler.
    virtual bool HandleArmEvent(const mdmCMouseInfo&);
    virtual bool HandleClickEvent(const mdmCMouseInfo&);
    virtual bool HandleCrossingEvent(const mdmCCrossingInfo&);
    virtual bool HandleDoubleClickEvent(const mdmCMouseInfo&);
    virtual bool HandleDragEvent(const mdmCMouseInfo&);
    virtual bool HandleMotionEvent(const mdmCMouseInfo&);
};


#endif  // #ifdef mdmGManipulatorEventHandler_h