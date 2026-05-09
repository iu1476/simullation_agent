/* -*- mode: c++ -*- */
#ifndef gtkGManipulatorEventHandler_h
#define gtkGManipulatorEventHandler_h


// Begin Local Includes

#include <mdmGManipulatorEventHandler.h>


// Forward declarations

class gtkGViewManipulationClient;


// Class definition

class gtkGManipulatorEventHandler : public mdmGManipulatorEventHandler
{
public:

    // Constructor.
    gtkGManipulatorEventHandler()
        : mdmGManipulatorEventHandler(), m_viewManipClient(0) {}

    // Destructor.
    ~gtkGManipulatorEventHandler();

    // Methods for handling various types of mouse events.  Each method returns
    // true if the event is handled and should not be passed to the next event
    // handler.
    virtual bool HandleArmEvent(const mdmCMouseInfo&);
    virtual bool HandleClickEvent(const mdmCMouseInfo&);
    virtual bool HandleDragEvent(const mdmCMouseInfo&);
    virtual bool HandleMotionEvent(const mdmCMouseInfo&);

    // Sets the view manipulation client.
    void SetClient(gtkGViewManipulationClient* client)
    {
        m_viewManipClient = client;
    }

private:

    // Data members.
    gtkGViewManipulationClient* m_viewManipClient; // 8, 1
};


#endif  // #ifdef gtkGManipulatorEventHandler_h