/* -*- mode: c++ -*- */
#ifndef qryGInclusiveDictProxy_h
#define qryGInclusiveDictProxy_h

#ifdef InterfacePragma
#pragma interface
#endif


//
// Includes
//

// Begin local includes
#include <qryGDictProxy.h>


//
// Forward declarations
//


//
// Class definition
//

class qryGInclusiveDictProxy : public qryGDictProxy
{

public:

    // Constructor

    qryGInclusiveDictProxy(bool trackRenames = false);

    // Destructor:

    virtual ~qryGInclusiveDictProxy();

protected:


    // virtuals from the base class that are overwritten to handle the
    // inclusive registration call instead of the regular qry register

    virtual void SynchRegister();

private:

    // Copy constructor and operators with no definitions:
    qryGInclusiveDictProxy(const qryGInclusiveDictProxy&);
    qryGInclusiveDictProxy& operator=(const qryGInclusiveDictProxy&);
    int operator==(const qryGInclusiveDictProxy&) const;
    int operator!=(const qryGInclusiveDictProxy&) const;

};


#endif  // #ifdef qryGInclusiveDictProxy_h