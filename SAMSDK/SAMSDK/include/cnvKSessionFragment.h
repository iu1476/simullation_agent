/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// cnvKSessionFragment.h
// 
// Provides access to the following members of the session Python interface:
// 
// .viewports (repository)
// .text (repository)
// .arrow (repository)
// .textDefaults
// .arrowDefaults
// .defaultViewportAnnotationOptions
// .currentViewportName
// .images (repository)
//
// Implements the following methods of the session Python interface:
// 
// .Arrow (arrow constructor)
// .Text (text constructor)
// .Viewport (viewport constructor)
// .Image (image constructor)
// .ImageFromMovie (image constructor from a movie frame)
// .map
//

#ifndef cnvKSessionFragment_h
#define cnvKSessionFragment_h

//
// Begin Local Includes
//
#include <sesKSessionFragment.h>

//
// Forward Declarations
//

//
// Class definition
//

class cnvKSessionFragment : public sesKSessionFragment
{
public:
    cnvKSessionFragment();
    ~cnvKSessionFragment();

    omuPrimitive* Copy() const;
    // Overridden virtual copy contstructor. This is the 
    // implementation of the copy method from the Gamma. 
    // etal (GOF) Prototype pattern.

// Member functions

    omuPrimitive* ViewportConstructor(omuArguments&);
    omuPrimitive* ImageConstructor(omuArguments&);
    omuPrimitive* ImageFromMovie(omuArguments&);
    omuPrimitive* Map(omuArguments&);


    omuPrimitive* GetViewport();

    omuPrimitive* GetAnnoAttr();
    omuPrimitive* GetCurrentVPName();
    omuPrimitive* DefaultViewportAnnotations();
    omuPrimitive* GetGraphicsOptionsIntObj();
    omuPrimitive* GetDrawingArea();
    omuPrimitive* GetImageRepository();
    omuPrimitive* DefaultImageOptions();
    omuPrimitive* DefaultMovieOptions();

    // inheritted method to modify command path to trigger query
    virtual QString CommandPath(const QString&, const QString&, omuArguments& args) const;
};


#endif  // #ifdef cnvKSessionFragment_h
