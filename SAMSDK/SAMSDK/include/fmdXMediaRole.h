/* -*- mode: c++ -*- */
#ifndef fmdXMediaRole_h
#define fmdXMediaRole_h

//
// Includes
//

// begin local includes

#include <omiSingletonExplicit.h>
#include <medMediaRole.h>
#include <fmdGraphicsInfo.h>

// Repair damage from Windows.h
#undef GetPrinter

//
// Forward declarations
//

class fmdContext;
class fmdMonitor;
class fmdPrinter;
class sesCGraphicsOptions;


//
// Class definition
//


// DNOTE:
//
// This is the class used to allocate fmdDisplay objects. This Role should be
// a singleton.

////////////////////////////////////////////////
// DNOTE: WARNING: TODO:
//
// The name of this class is misleading. It should be named fmdMediaRole, which 
// directly reflects its intent: the (graphics) Media for FOX. This may either be
// basd on XWindows or Windows as handled via FOX.
//
// The term XMediaRole is a carry-over from an earlier design where the intent
// was to define media roles directly based on the "vendor" environment: i.e.
// X for XWIndows on unix, Windows for Microsoft, etc. This approach was 
// usurped by use of FOX, whereby the notion of "media" was attributed directly
// to the use of FOX itself. This step is also consistent with the original design
// of a graphics media (as abstracted by med_MediaRole), thus the remaining issue
// is simply the name of this class: fmdXMediaRole. It should be changed in the
// future.
////////////////////////////////////////////////


class fmdXMediaRole : public omiSingletonExplicit<fmdXMediaRole>, public medMediaRole
{
public:

    // DNOTE: 
    //
    // The argument "attachedToGui" indicates whether we will be displaying
    // graphics in windows seen via the GUI, If it is false, the user is
    // operating in a "noGUI" mode which is a user level option of ABAQUS/CAE and
    // ABAQUS/Viewer.
    //
    // The attachedToGui flag usurps the older "bWantGraphics" which originally
    // prompted the older X media role to replace a GL (or X) context with a
    // software only "nogui" context. (see "AllocateResources" below.
    //

    fmdXMediaRole(bool bAttachedToGui);
    ~fmdXMediaRole();

    // Allocate the graphics resources necessary to execute onCaeGraphicsStartup,
    // namely the (GLX | WGL) contexts necessary to determine OpenGL characteristics
    // like vendor, renderer, version, etc. Synchronize
    // the defaultGraphicsOptions with the resources effectively allocated.
    // This is called during initial startup and will be followed by the call
    // to onCaeGraphicsStartup, and then by AllocateResources(). 
    // It will throw an exception if it cannot allocate the necessary graphics
    // resources
    void AllocateGraphicsStartupResources(sesCGraphicsOptions* const pDefaultGraphicsOptions);

    // Reallocate graphics resources if necessary (based on the options that 
    // where selected by the user during onCaeGraphicsStartup). Issue warnings
    // where it was not possible to comply with the defaultGraphicsOptions.
    // Copy the graphicsOptions to the provided object
    void AllocateResources(bool bWantGraphics, sesCGraphicsOptions* const pDefaultGraphicsOptions);


    // fmd accessors
    fmdMonitor& Monitor() { return *m_pMonitor; }
    fmdPrinter& Printer() { return *m_pPrinter; }
    fmdMonitor* GetMonitorPtr() { return m_pMonitor; }
    fmdGraphicsInfo GetGraphicsInfo() const;


    ///////////////////////
    // Query graphics info
    int GetGLVersionMajor() const;
    int GetGLVersionMinor() const;
    int GetAdjustedGLVersionMajor() const;
    int GetAdjustedGLVersionMinor() const;

    QString GetGLVersionString() const;
    QString GetGLVendorString() const;
    QString GetGLRendererString() const;
    QString GetGLExtensionsString() const;
    QString GetGLExtraVersionString() const;

    int GetGLXServerVersionMajor() const;
    int GetGLXServerVersionMinor() const;
    QString GetGLXServerVendor() const;
    QString GetGLXServerExtraVersionString() const;

    int GetGLXClientVersionMajor() const;
    int GetGLXClientVersionMinor() const;
    QString GetGLXClientVendor() const;
    QString GetGLXClientExtraVersionString() const;


    // get the med monitor and printer
    medMonitor* GetMonitor() const;
    medPrinter* GetPrinter() const;



private:

    fmdContext* m_pContext;

    fmdMonitor* m_pMonitor;
    fmdPrinter* m_pPrinter;
    bool          m_bAttachedToGui;

    // Hidden
    fmdXMediaRole(const fmdXMediaRole&);
    fmdXMediaRole& operator=(const fmdXMediaRole&);
    int operator==(const fmdXMediaRole&) const;
    int operator!=(const fmdXMediaRole&) const;
};


#endif  // #ifdef fmdXMediaRole_h