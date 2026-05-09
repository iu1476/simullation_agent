/* -*- mode: c++ -*- */
#ifndef kerExtAccessMdbFragment_h
#define kerExtAccessMdbFragment_h

#include <basMdbFragment.h>


// Forward Declarations

class omuArguments;

// Class definition

class kerExtAccessMdbFragment : public basMdbFragment
{
public:

    kerExtAccessMdbFragment();
    ~kerExtAccessMdbFragment();

    omuPrimitive* Copy() const;
    omuPrimitive* GetUserData() const;

private:
    static omuInterfaceObj::methodTable methods[];
    static omuInterfaceObj::memberTable members[];
};

#endif
