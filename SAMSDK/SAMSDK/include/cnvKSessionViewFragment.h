/* -*- mode: c++ -*- */
#ifndef cnvKSessionViewFragment_h
#define cnvKSessionViewFragment_h

//
// Begin Local Includes
//
#include <cowBtreeStringInt.h>
#include <sesKSessionFragment.h>


//
// Forward declarations 
//

class omuPrimitive;
class omuArguments;

//
// Class definition
//

class cnvKSessionViewFragment : public sesKSessionFragment
{
public:
    cnvKSessionViewFragment();
    ~cnvKSessionViewFragment();

    omuPrimitive* Copy() const;
    // Overridden virtual copy contstructor. This is the 
    // implementation of the copy method from the Gamma. 
    // etal (GOF) Prototype pattern.

    omuPrimitive* GetView();
    // Retrieve the view repository
    omuPrimitive* View(omuArguments& args);
    // Add a new view to the repository

private:
    cowBtreeStringInt viewNameToViewEnumMap;
};

#endif  // #ifdef cnvKSessionViewFragment_h