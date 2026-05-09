/* -*- mode: c++ -*- */
#ifndef asoKLayerFragment_h
#define asoKLayerFragment_h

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

class asoKLayerFragment : public  sesKLayerFragment
{
public:
    // Constructors, Destructor

    asoKLayerFragment();
    ~asoKLayerFragment();

    //
    // Overridden virtual copy constructor
    //
    omuPrimitive* Copy() const;

    virtual void SetObjectToDisplay(omuArguments& args) const;
    virtual omuPrimitive* GetObjectToDisplay() const;
    virtual void SetValuesFromArgs(omuArguments& args);

    //////////////////////////////////////////////////////////////
    // Member functions
    omuPrimitive* GetAssemblyDisplay();

private:
};

#endif  // #ifdef asoKLayerFragment_h