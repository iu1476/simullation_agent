/* -*- mode: c++ -*- */
#ifndef cnvKSessionGraphicsStartFrag_h
#define cnvKSessionGraphicsStartFrag_h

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

class cnvKSessionGraphicsStartFrag : public sesKSessionFragment
{
public:
    cnvKSessionGraphicsStartFrag();
    ~cnvKSessionGraphicsStartFrag();

    omuPrimitive* Copy() const;
    // Overridden virtual copy contstructor. This is the 
    // implementation of the copy method from the Gamma. 
    // etal (GOF) Prototype pattern.

// Member functions
    omuPrimitive* GetDefaultGraphicsOptionsIntObj();
    omuPrimitive* GetGraphicsInfoIntObj();
};


#endif  // #ifdef cnvKSessionGraphicsStartFrag_h