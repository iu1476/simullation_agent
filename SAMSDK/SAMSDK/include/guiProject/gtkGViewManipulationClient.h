/* -*- mode: c++ -*- */
#ifndef gtkGViewManipulationClient_h
#define gtkGViewManipulationClient_h


// Begin local includes
#include <QString>

// Forward declarations

class mdmCMouseInfo;


// Class definition

class gtkGViewManipulationClient
{
public:

    // Types for view manipulation modes.
    enum ModeType
    {
        NONE, PAN, ROTATE, ZOOM, ALT_PAN, ALT_ROTATE, ALT_ZOOM
    };

    // Constructor.
    gtkGViewManipulationClient() {}

    // Destructor.
    virtual ~gtkGViewManipulationClient();

    // Returns the client's name (in English).
    virtual QString GetName() const = 0;

    // Returns the client's name that may be displayed in the GUI.
    virtual QString GetDisplayName() const = 0;

    // Returns the text for the client's pan, rotate, and zoom shortcut,
    // respectively.
    virtual QString GetPanShortcutText() const = 0;
    virtual QString GetRotateShortcutText() const = 0;
    virtual QString GetZoomShortcutText() const = 0;

    // Returns true if the client tracks the drag direction horizontally for
    // zoom or false if vertically.
    virtual bool IsZoomDragHorizontal() const = 0;

    // Performs view manipulations based on the given mouse information;
    // returns true if view manipulations are performed or false if the mouse
    // information does not concern view manipulations.
    virtual bool ViewManipulation(const mdmCMouseInfo&) = 0;

    // Notifies the specified viewport that a view manipulation mode either is
    // to be installed or has just ended as a result of the latest event.  The
    // mode is to be installed if the mode-began flag is true, or the mode has
    // just ended if the flag is false.
    virtual void NotifyViewport(int viewportId, bool modeBegan) = 0;

    // Returns the type of the currently installed view manipulation mode.
    virtual ModeType GetCurrentMode() const = 0;

    // Performs necessary actions upon the termination of a view manipulation
    // mode.  The type of the terminated mode is passed into this method.
    virtual void OnModeEnded(ModeType) = 0;
};


#endif  // #ifdef gtkGViewManipulationClient_h