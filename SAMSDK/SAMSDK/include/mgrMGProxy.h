/* -*- mode: c++ -*- */
#ifndef mgrMGProxy_h
#define mgrMGProxy_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//


// Begin local includes

#include <attAttrib.h>

//
// Forward declerations
//

class gmlGeometricComponent;
class mgrMGController;

//
// Constants
//


//
// Class definition
//


class mgrMGProxy : public attAttrib
{
public:

    // Constructors, Destructor

    mgrMGProxy(const gmlGeometricModel*);

    ~mgrMGProxy();

    // Member functions

    mgrMGController* GetMGController() const { return mGController; }

private:


    mgrMGController* mGController;


    void AttachToOwner();

    //
    //  operators & constructors not implemented
    //

    mgrMGProxy(const mgrMGProxy&);
    mgrMGProxy& operator=(const mgrMGProxy&);
    bool operator==(const mgrMGProxy&) const;
    bool operator!=(const mgrMGProxy&) const;

    void CopyTo(const gmlGeometricComponent*);
};

extern mgrMGProxy* mgrGetMGProxy(const gmlGeometricModel*);

#endif  // #ifdef mgrMGProxy_h