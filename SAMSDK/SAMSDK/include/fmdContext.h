#ifndef fmdContext_h
#define fmdContext_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//


// begin local includes


#include <fmdMonitor.h>
class QImage;
class FXVisual;
class QApplication;

#include <sesCGraphicsOptions.h>
#include <fmdGraphicsInfo.h>


//
// Forward declarations
//


class fmdMonitor;
class fmdPrinter;

//
// Class definition
//


class fmdContext : public fmdMonitor
{
public:

    fmdContext( QApplication *pAppContext, bool bAttachedToGui );
    virtual ~fmdContext();

    // Allocate graphics resources necessary during execution of onCaeGraphicsStartup
    // (function defined in the environment file). The function tries to allocate the
    // graphics resources as established by rDefaultGraphicsOptions,
    virtual bool AllocateGraphicsStartupResources( const sesCGraphicsOptions & rDefaultGraphicsOptions ) = 0;

    // Allocate graphics resources necessary for normal execution. The function tries to 
    // allocate the graphics resources as established by rDefaultGraphicsOptions.
    virtual bool AllocateResources( const sesCGraphicsOptions & rDefaultGraphicsOptions );

    // Get the abstractions
    virtual fmdMonitor* AllocMonitor();
    virtual fmdPrinter* AllocPrinter();

    virtual float GetXRes() const { return m_kr32HorzScreenRes; }
    virtual float GetYRes() const { return m_kr32VertScreenRes; }

    // Modify the renderer state according to the graphics options passed as an argument
    virtual void SetGraphicsOptions( const sesCGraphicsOptions & ) = 0;
    virtual const sesCGraphicsOptions& ConstGetGraphicsOptions() const;

    // Provide access to the OpenGL graphics information
    virtual fmdGraphicsInfo *GetGraphicsInfo() = 0;

public:

protected:

    sesCGraphicsOptions m_graphicsOptions; // 168

    uint m_ulTransparentPixel; // 344, 86
			    // Transparent pixel value (overlay plane only)
    uint m_ulRedPixelOverlay; // 348, 87
    uint m_ulYellowPixelOverlay; // 352, 88
    uint m_ulWhitePixelOverlay; // 356, 89
    uint m_ulOrangePixelOverlay;  // 360, 90

    float m_kr32HorzScreenRes; // 364, 91 Resolution is in Pixels per MM
    float m_kr32VertScreenRes; // 368, 92

    FXVisual *m_pVisual; // 376, 47

    enum 
    { 
        NoResources, 
        StartupResources, 
        AllResources 
    } m_eResourcesAquired; // 384, 96

    int m_i32LastRenderedViewportId; // 388, 97
    // Set to the id of the last viewport that was 
    // either Draft'ed or Paint'ed; 
    // Set to -1 at start up, when a new viewport is
    // created and when an existing viewport is rebound


    // Release owned resources
    virtual void ReleaseResources();

public:
    // Unit conversions
    int MMtoHorzPixels( float in_r32HorzMM );
	    // Number of horizontal screen Pixels corresponding to a given 
	    // distance
    int MMtoVertPixels( float in_r32VertMM );
	    // Number of vertical screen Pixels corresponding to a given 
	    // distance

private:
    // Hidden
    fmdContext(const fmdContext&);
    fmdContext& operator=(const fmdContext&);
    int operator==(const fmdContext&) const;
    int operator!=(const fmdContext&) const;
};


inline const sesCGraphicsOptions& fmdContext::ConstGetGraphicsOptions() const
{
    return m_graphicsOptions;
}


inline int fmdContext::MMtoHorzPixels( float in_r32HorzMM )
{
    return (int) ( ( in_r32HorzMM * m_kr32HorzScreenRes ) + 0.5f );
}


inline int fmdContext::MMtoVertPixels( float in_r32VertMM )
{
    return (int) ( ( in_r32VertMM * m_kr32VertScreenRes ) + 0.5f );
}

#endif  // #ifdef fmdContext_h
