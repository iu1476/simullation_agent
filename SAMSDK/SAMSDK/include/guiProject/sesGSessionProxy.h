/* -*- mode: c++ -*- */
#ifndef sesGSessionProxy_h
#define sesGSessionProxy_h

// Begin local includes
#include <qryGProxy.h>

//
// Forward declarations
//

class sesGSessionProxy : public qryGProxy
{

public:

    // Constructor and destructor:
    sesGSessionProxy();

    ~sesGSessionProxy();

    int GetCurrentID();
    // ID of the current viewport

private:
    // Copy constructor and operators with no definitions:
    sesGSessionProxy(const sesGSessionProxy&);
    sesGSessionProxy& operator=(const sesGSessionProxy&);
    int operator==(const sesGSessionProxy&) const;
    int operator!=(const sesGSessionProxy&) const;

};

#endif  // #ifdef sesGSessionProxy_h