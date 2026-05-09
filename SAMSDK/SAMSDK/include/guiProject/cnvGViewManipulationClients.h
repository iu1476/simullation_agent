/* -*- mode: c++ -*- */
#ifndef cnvGViewManipulationClients_h
#define cnvGViewManipulationClients_h


// Begin local includes

#include <gtkGViewManipulationClient.h>


// Forward declarations

class mdmCMouseInfo;


// Class definitions

// Base class for all view manipulation clients defined within this file.
class cnvGViewManipulationClient : public gtkGViewManipulationClient
{
protected:

    // Constructor.
    cnvGViewManipulationClient()
        :   gtkGViewManipulationClient(),
            m_mode(NONE) {}

    // Destructor.
    ~cnvGViewManipulationClient();

    // Installs the pan, rotate, and zoom mode, respectively. 
    void InstallPanMode(bool useAlternateMode = false);
    void InstallRotateMode(bool useAlternateMode = false);
    void InstallZoomMode(bool useAlternateMode = false);

    // Uninstalls the current view manipulation mode.
    void UninstallCurrentMode();

    // Notifies the specified viewport that a view manipulation mode either is
    // to be installed or has just ended as a result of the latest event.  The
    // mode is to be installed if the mode-began flag is true, or the mode has
    // just ended if the flag is false.
    virtual void NotifyViewport(int viewportId, bool modeBegan);

    // Returns the type of the currently installed view manipulation mode.
    virtual ModeType GetCurrentMode() const;

    // Performs necessary actions upon the termination of a view manipulation
    // mode.  The type of the terminated mode is passed into this method.
    virtual void OnModeEnded(ModeType);

    // Data member.
    ModeType m_mode; // 8, 2
};

// View manipulations for SAM/CAE
//   Pan    - Ctrl+Alt+MB2
//   Rotate - Ctrl+Alt+MB1
//   Zoom   - Ctrl+Alt+MB3
//   Alternate Pan    - Ctrl+Alt+Shift+MB2
//   Alternate Rotate - Ctrl+Alt+Shift+MB1
//   Alternate Zoom   - Ctrl+Alt+Shift+MB3
class cnvGSAMViewManip : public cnvGViewManipulationClient
{
public:

    // Constructor.
    cnvGSAMViewManip() : cnvGViewManipulationClient() {}

    // Destructor.
    ~cnvGSAMViewManip();

    // Returns the client's name (in English).
    virtual QString GetName() const;

    // Returns the client's name that may be displayed in the GUI.
    virtual QString GetDisplayName() const;

    // Returns the shortcut text for pan, rotate, and zoom, respectively.
    virtual QString GetPanShortcutText() const;
    virtual QString GetRotateShortcutText() const;
    virtual QString GetZoomShortcutText() const;

    // Returns true if the client tracks the drag direction horizontally for
    // zoom or false if vertically.
    virtual bool IsZoomDragHorizontal() const;

    // Performs view manipulations based on the given mouse information;
    // returns true if view manipulations are performed or false if the mouse
    // information does not concern view manipulations.
    virtual bool ViewManipulation(const mdmCMouseInfo&);
};

// View manipulations for CATIA
//   Pan    - MB2
//   Rotate - MB2+MB1 or MB2+MB3
//   Zoom   - MB2+MB1-MB1 or MB2+MB3-MB3
class cnvGCatiaViewManip : public cnvGViewManipulationClient
{
public:

    // Constructor.
    cnvGCatiaViewManip()
        : cnvGViewManipulationClient(),
        m_panModePending(false),
        m_blocking(false) {}

    // Destructor.
    ~cnvGCatiaViewManip();

    // Returns the client's name (in English).
    virtual QString GetName() const;

    // Returns the client's name that may be displayed in the GUI.
    virtual QString GetDisplayName() const;

    // Returns the shortcut text for pan, rotate, and zoom, respectively.
    virtual QString GetPanShortcutText() const;
    virtual QString GetRotateShortcutText() const;
    virtual QString GetZoomShortcutText() const;

    // Returns true if the client tracks the drag direction horizontally for
    // zoom or false if vertically.
    virtual bool IsZoomDragHorizontal() const;

    // Performs view manipulations based on the given mouse information;
    // returns true if view manipulations are performed or false if the mouse
    // information does not concern view manipulations.
    virtual bool ViewManipulation(const mdmCMouseInfo&);

private:

    // Data members.
    bool m_panModePending;
    bool m_blocking;
};

// View manipulations for HyperView
//   Pan    - Ctrl+MB3
//   Rotate - Ctrl+MB1
//   Zoom   - Ctrl+MB2
// Note: HyperView uses Ctrl+MB2 for Circle Zoom.  SAM/CAE does not support
//       such zoom view manipulation and, therefore, uses Ctrl+MB2 for Vertical
//       Zoom for the HyperView mode.
class cnvGHyperViewViewManip : public cnvGViewManipulationClient
{
public:

    // Constructor.
    cnvGHyperViewViewManip()
        : cnvGViewManipulationClient(),
        m_rotateModePending(false),
        m_prevModifier(-1) {}

    // Destructor.
    ~cnvGHyperViewViewManip();

    // Returns the client's name (in English).
    virtual QString GetName() const;

    // Returns the client's name that may be displayed in the GUI.
    virtual QString GetDisplayName() const;

    // Returns the shortcut text for pan, rotate, and zoom, respectively.
    virtual QString GetPanShortcutText() const;
    virtual QString GetRotateShortcutText() const;
    virtual QString GetZoomShortcutText() const;

    // Returns true if the client tracks the drag direction horizontally for
    // zoom or false if vertically.
    virtual bool IsZoomDragHorizontal() const;

    // Performs view manipulations based on the given mouse information;
    // returns true if view manipulations are performed or false if the mouse
    // information does not concern view manipulations.
    virtual bool ViewManipulation(const mdmCMouseInfo&);

private:

    // Data members.
    bool m_rotateModePending;
    int  m_prevModifier;
};

// View manipulations for Pro/ENGINEER
//   Pan    - Shift+MB2
//   Rotate - MB2
//   Zoom   - Ctrl+MB2
class cnvGProEngineerViewManip : public cnvGViewManipulationClient
{
public:

    // Constructor.
    cnvGProEngineerViewManip()
        : cnvGViewManipulationClient(),
        m_rotateModePending(false),
        m_prevModifier(-1) {}

    // Destructor.
    ~cnvGProEngineerViewManip();

    // Returns the client's name (in English).
    virtual QString GetName() const;

    // Returns the client's name that may be displayed in the GUI.
    virtual QString GetDisplayName() const;

    // Returns the shortcut text for pan, rotate, and zoom, respectively.
    virtual QString GetPanShortcutText() const;
    virtual QString GetRotateShortcutText() const;
    virtual QString GetZoomShortcutText() const;

    // Returns true if the client tracks the drag direction horizontally for
    // zoom or false if vertically.
    virtual bool IsZoomDragHorizontal() const;

    // Performs view manipulations based on the given mouse information;
    // returns true if view manipulations are performed or false if the mouse
    // information does not concern view manipulations.
    virtual bool ViewManipulation(const mdmCMouseInfo&);

private:

    // Data members.
    bool m_rotateModePending;
    int  m_prevModifier;
};

// View manipulations for SolidWorks
//   Pan    - Ctrl+MB2
//   Rotate - MB2
//   Zoom   - Shift+MB2
class cnvGSolidWorksViewManip : public cnvGViewManipulationClient
{
public:

    // Constructor.
    cnvGSolidWorksViewManip()
        : cnvGViewManipulationClient(),
        m_rotateModePending(false),
        m_prevModifier(-1) {}

    // Destructor.
    ~cnvGSolidWorksViewManip();

    // Returns the client's name (in English).
    virtual QString GetName() const;

    // Returns the client's name that may be displayed in the GUI.
    virtual QString GetDisplayName() const;

    // Returns the shortcut text for pan, rotate, and zoom, respectively.
    virtual QString GetPanShortcutText() const;
    virtual QString GetRotateShortcutText() const;
    virtual QString GetZoomShortcutText() const;

    // Returns true if the client tracks the drag direction horizontally for
    // zoom or false if vertically.
    virtual bool IsZoomDragHorizontal() const;

    // Performs view manipulations based on the given mouse information;
    // returns true if view manipulations are performed or false if the mouse
    // information does not concern view manipulations.
    virtual bool ViewManipulation(const mdmCMouseInfo&);

private:

    // Data members.
    bool m_rotateModePending;
    int  m_prevModifier;
};

// View manipulations for Unigraphics
//   Pan    - MB2+MB3 or Shift+MB2
//   Rotate - MB2
//   Zoom   - MB2+MB1 or Ctrl+MB2
class cnvGUnigraphicsViewManip : public cnvGViewManipulationClient
{
public:

    // Constructor.
    cnvGUnigraphicsViewManip()
        : cnvGViewManipulationClient(),
        m_rotateModePending(false),
        m_blocking(false) {}

    // Destructor.
    ~cnvGUnigraphicsViewManip();

    // Returns the client's name (in English).
    virtual QString GetName() const;

    // Returns the client's name that may be displayed in the GUI.
    virtual QString GetDisplayName() const;

    // Returns the shortcut text for pan, rotate, and zoom, respectively.
    virtual QString GetPanShortcutText() const;
    virtual QString GetRotateShortcutText() const;
    virtual QString GetZoomShortcutText() const;

    // Returns true if the client tracks the drag direction horizontally for
    // zoom or false if vertically.
    virtual bool IsZoomDragHorizontal() const;

    // Performs view manipulations based on the given mouse information;
    // returns true if view manipulations are performed or false if the mouse
    // information does not concern view manipulations.
    virtual bool ViewManipulation(const mdmCMouseInfo&);

private:

    // Data members.
    bool m_rotateModePending;
    bool m_blocking;
};

#endif  // #ifdef cnvGViewManipulationClients_h