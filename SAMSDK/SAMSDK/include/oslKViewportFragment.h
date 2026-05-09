/* -*- mode: c++ -*- */
#ifndef oslKViewportFragment_h
#define oslKViewportFragment_h


// Begin Local Includes

#include <sesKViewportFragment.h>


// Forward declarations

class omuPrimitive;


// Class definition

class oslKViewportFragment : public sesKViewportFragment
{
public:

    oslKViewportFragment();
    ~oslKViewportFragment();

    virtual omuPrimitive* Copy() const;

    omuPrimitive* GetSelectionOptions() const;

private:

    void SetMethodsAndMembers();

    static omuInterfaceObj::methodTable methods[];
    static omuInterfaceObj::memberTable members[];
};


#endif  // #ifdef oslKViewportFragment_h