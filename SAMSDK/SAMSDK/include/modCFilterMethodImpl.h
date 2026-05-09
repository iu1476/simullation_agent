/* -*- mode: c++ -*- */
#ifndef modCFilterMethodImpl_h
#define modCFilterMethodImpl_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//
#include <modCMethodImpl.h>
#include <cowListInt.h> 
#include <omuPrimStrDictionary.h> 

//
// Forward Declarations
//

//
// Class definition
//

class modCFilterMethodImpl : public modCMethodImpl
{
public:
    // Constructors, Destructor
    modCFilterMethodImpl(const omuPrimStrDictionary&);
    ~modCFilterMethodImpl();
    //
    // Get the value of the various filter buttons
    //
    cowListInt GetFilterState() { return filterState; };
    virtual void Reset(const omuPrimStrDictionary&) = 0;

protected:
    cowListInt filterState;
    omuPrimStrDictionary visInfo;

};

#endif  // #ifdef modCFilterMethodImpl_h