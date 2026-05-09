/* -*- mode: c++ -*- */
#ifndef oslGRubberBandDMClient_h
#define oslGRubberBandDMClient_h


// Begin local includes

#include <oslGDirectManipulationClient.h>


// Forward declarations

class mdmCCrossingInfo;
class mdmCMouseInfo;


// Class definition

class oslGRubberBandDMClient : public oslGDirectManipulationClient
{
public:

    // Constructor.
    oslGRubberBandDMClient() : oslGDirectManipulationClient(false) {}

    // Destructor.
    ~oslGRubberBandDMClient();

    // Returns the receiver ID for direct manipulations for rubber band.
    virtual int GetId();

    // Methods for handling various types of mouse events.  Each method returns
    // true if the event is handled and should not be passed to the next event
    // handler.
    virtual bool HandleArmEvent(const mdmCMouseInfo&);
    virtual bool HandleClickEvent(const mdmCMouseInfo&);
    virtual bool HandleCrossingEvent(const mdmCCrossingInfo&);
    virtual bool HandleDragEvent(const mdmCMouseInfo&);
    virtual bool HandleMotionEvent(const mdmCMouseInfo&);
};


#endif  // #ifdef oslGRubberBandDMClient_h