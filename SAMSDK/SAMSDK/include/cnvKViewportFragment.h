/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// cnvKViewportFragment.h
//     
// (The functionality implemented by this class was previouly implemented in
// cnvKDisplayFragment and cnvKViewFragment)
//
// Provides access to the '.viewportAnnotationOptions' member of the 'viewport' 
// Python interface.
//

#ifndef cnvKViewportFragment_h
#define cnvKViewportFragment_h

//
// Begin Local Includes
//
#include <sesKViewportFragment.h>

//
// Forward declarations 
//

class omuPrimitive;

//
// Class definition
//

class cnvKViewportFragment : public sesKViewportFragment
{
public:
    cnvKViewportFragment();
    cnvKViewportFragment(const cnvKViewportFragment&);
    ~cnvKViewportFragment();

    omuPrimitive* Copy() const;
    // Overridden virtual copy contstructor. This is the 
    // implementation of the copy method from the Gamma. 
    // etal (GOF) Prototype pattern.

    omuPrimitive* GetViewportAnnotations();
    omuPrimitive* GetImageOptions();
    omuPrimitive* GetMovieOptions();

    // Viewport Commands
    omuPrimitive* Move(omuArguments&);
    omuPrimitive* Raise(omuArguments&);
    omuPrimitive* Lower(omuArguments&);
    omuPrimitive* Current(omuArguments&);
    omuPrimitive* SetValues(omuArguments&);
    omuPrimitive* SetDisplay(omuArguments&);
    omuPrimitive* SetXYPlot(omuArguments&);
    omuPrimitive* ClearXYPlot(omuArguments&);
    omuPrimitive* Maximize(omuArguments&);
    omuPrimitive* Minimize(omuArguments&);
    omuPrimitive* Restore(omuArguments&);
    omuPrimitive* TimeDisplay(omuArguments&);
    omuPrimitive* ForceRefresh(omuArguments&);
    // Member functions
    omuPrimitive* Origin();
    omuPrimitive* Width();
    omuPrimitive* Height();
    omuPrimitive* Name();
    omuPrimitive* BorderVisible();
    omuPrimitive* TitleVisible();
    omuPrimitive* WindowState();
    omuPrimitive* IconOrigin();
    omuPrimitive* IconWidth();
    omuPrimitive* IconHeight();
    omuPrimitive* CurrentOrigin();
    omuPrimitive* CurrentWidth();
    omuPrimitive* CurrentHeight();
    omuPrimitive* TitleString();
    omuPrimitive* TitleStyle();
    omuPrimitive* DisplayMode();
    omuPrimitive* VisibleLayers();
    omuPrimitive* CurrentLayer();
    omuPrimitive* ViewManipLayers();
    omuPrimitive* PlotStateLayers();
    omuPrimitive* PlotOptionsLayers();
    omuPrimitive* AnimationLayers();
    omuPrimitive* FieldOutputLayers();
    omuPrimitive* LayerOffsetFactor();
    omuPrimitive* GetLayerAttr();
    omuPrimitive* ShowFrustum();
    omuPrimitive* ApplyLinkedViewportCommands();
    omuPrimitive* GetView();

    // inheritted method to modify command path to trigger query
    virtual QString CommandPath(const QString&, const QString&, omuArguments& args) const;
};

#endif  // #ifdef cnvKViewportFragment_h