/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
#ifndef medMediaRole_h
#define medMediaRole_h

//
// Begin Local Includes
//
#include <QString>

//
// Forward declarations
//

class medMonitor;
class medPrinter;
class sesCGraphicsOptions;

//
// Class definition
//

class medMediaRole
{
public:

    medMediaRole() {}
    virtual ~medMediaRole();

    ///////////////////////
    // Resource allocation

    // Allocate the graphics resources necessary to execute onCaeGraphicsStartup,
    // Synchronize the defaultGraphicsOptions with the resources effectively allocated.
    // This is called during initial startup and will be followed by the call
    // to onCaeGraphicsStartup, and then by AllocateResources(). 
    // It will throw an fmd_Exception if it cannot allocate the necessary graphics
    // resources
    virtual void AllocateGraphicsStartupResources(sesCGraphicsOptions* const pDefaultGraphicsOptions) = 0;

    // Reallocate graphics resources if necessary (based on the options that 
    // where selected by the user during onCaeGraphicsStartup). Issue warnings
    // where it was not possible to comply with the defaultGraphicsOptions.
    // Copy the graphicsOptions to the provided object
    virtual void AllocateResources(bool bWantGraphics, sesCGraphicsOptions* const pDefaultGraphicsOptions) = 0;

    ///////////////////////
    // Query graphics info

    // Retrieve the OpenGL version reported by the OpenGL driver
    // -1 if we were not yet able to determine them
    virtual int GetGLVersionMajor() const = 0;
    virtual int GetGLVersionMinor() const = 0;

    // Retrieve the lower of the reported GL version reported by the OpenGL 
    // driver or the GL version supported by the current GLX client and server
    virtual int GetAdjustedGLVersionMajor() const = 0;
    virtual int GetAdjustedGLVersionMinor() const = 0;

    // Return the strings provided by OpenGL.
    virtual QString GetGLVersionString() const = 0;
    virtual QString GetGLVendorString() const = 0;
    virtual QString GetGLRendererString() const = 0;
    virtual QString GetGLExtensionsString() const = 0;

    // Returns the part of the version string that was not used to 
    // determine the version
    virtual QString GetGLExtraVersionString() const = 0;

    // Retrieve the Server info
    virtual int GetGLXServerVersionMajor() const = 0;
    virtual int GetGLXServerVersionMinor() const = 0;
    virtual QString GetGLXServerVendor() const = 0;
    virtual QString GetGLXServerExtraVersionString() const = 0;

    // Retrieve the Client info
    virtual int GetGLXClientVersionMajor() const = 0;
    virtual int GetGLXClientVersionMinor() const = 0;
    virtual QString GetGLXClientVendor() const = 0;
    virtual QString GetGLXClientExtraVersionString() const = 0;

    ///////////////////////
    // get the monitor and printer
    virtual medMonitor* GetMonitor() const = 0;
    virtual medPrinter* GetPrinter() const = 0;

private:

    //
    // Copy constructor and operators with no definitions:
    //
    medMediaRole(const medMediaRole&);
    medMediaRole& operator=(const medMediaRole&);
    int operator==(const medMediaRole&) const;
    int operator!=(const medMediaRole&) const;
};

#endif  // #ifdef medMediaRole_h