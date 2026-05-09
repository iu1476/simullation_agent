/* -*- mode: c++ -*- */
#ifndef modCToggleMethodImpl_h
#define modCToggleMethodImpl_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//
#include <modCMethodImpl.h>
#include <cowListInt.h> 
#include <cowListString.h> 

//
// Forward Declarations
//

//
// Class definition
//

class modCToggleMethodImpl : public modCMethodImpl
{
public:
    // Constructors, Destructor

    modCToggleMethodImpl(
        const cowListString& list,
        const cowListInt&,
        const cowListString& aliases
    );

    virtual ~modCToggleMethodImpl();

    cowListInt GetToggleState() { return toggleState; };


protected:
    cowListString toggles; // 24
    cowListInt toggleState; // 56
    cowListString toggleAliases; // 88

};


#endif  // #ifdef modCToggleMethodImpl_h