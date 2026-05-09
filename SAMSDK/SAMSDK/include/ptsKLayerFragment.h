/* -*- mode: c++ -*- */
#ifndef ptsKLayerFragment_h
#define ptsKLayerFragment_h

//
// Begin Local Includes
//
#include <sesKLayerFragment.h>

//
// Forward declarations 
//

//
// Class definition
//

class ptsKLayerFragment : public  sesKLayerFragment
{
public:
    // Constructors, Destructor

    ptsKLayerFragment();
    ~ptsKLayerFragment();

    //
    // Overridden virtual copy constructor
    //
    omuPrimitive* Copy() const;


    virtual void SetObjectToDisplay(omuArguments& args) const;
    virtual omuPrimitive* GetObjectToDisplay() const;
    virtual void SetValuesFromArgs(omuArguments& args);

    //////////////////////////////////////////////////////////////
    // Member functions
    omuPrimitive* GetPartDisplay();

private:

};

#endif  // #ifdef ptsKLayerFragment_h