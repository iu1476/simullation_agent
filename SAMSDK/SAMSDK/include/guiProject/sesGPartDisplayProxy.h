/* -*- mode: c++ -*- */
#ifndef sesGPartDisplayOptionsProxy_h
#define sesGPartDisplayOptionsProxy_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: sesGPartDisplayOptionsProxy.h
//
// Description:
//
//    Keep an eye on the partDisplayOptions member of the current viewport.  

//
// Includes
//

//
// Begin local includes
//

#include <sesGDisplayOptionsProxy.h>
#include <sesGSessionState.h>

//
// Class definition
//

class sesGPartDisplayProxy : public sesGDisplayOptionsProxy
{

public:

    // Constructor and destructor:
    sesGPartDisplayProxy(int);
    ~sesGPartDisplayProxy();

    int GetViewport() { return viewport; }

    void ResetPathToObject(int id);

private:

    // Copy constructor and operators with no definitions:
    sesGPartDisplayProxy( const sesGPartDisplayProxy & );
    sesGPartDisplayProxy & operator=( const sesGPartDisplayProxy & );

    int viewport;
    static void SessionCB(void *, bool);

};

#endif  // #ifdef sesGPartDisplayOptionsProxy_h



