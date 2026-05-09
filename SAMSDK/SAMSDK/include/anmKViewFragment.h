/* -*- mode: c++ -*- */
#ifndef anmKViewFragment_h
#define anmKViewFragment_h

//
// SECTION: System includes
//

//
// Begin Local Includes
//
#include <sesKViewportFragment.h>

//
// SECTION: Forward declarations 
//

//
// SECTION: Class definition
//

class anmKViewFragment : public sesKViewportFragment
{
public:
    anmKViewFragment();
    anmKViewFragment(const anmKViewFragment&);
    ~anmKViewFragment();

    //
    // Overridden virtual copy constructor
    //
    omuPrimitive* Copy() const;
    //////////////////////////////////////////////////////////////
    // Methods

    //////////////////////////////////////////////////////////////
    // Members

    omuPrimitive* GetAnimConnect();
    omuPrimitive* GetAnimator();

private:
};

#endif  // #ifdef anmKViewFragment_h