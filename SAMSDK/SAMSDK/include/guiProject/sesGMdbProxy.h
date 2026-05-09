/* -*- mode: c++ -*- */
#ifndef sesGMdbProxy_h
#define sesGMdbProxy_h
///////////////////////////////////////////////////////////////////////////////
//
// File Name: sesGMdbProxy.h
//
// Description:
//
//    This file contains the definition of the sesGMdbProxy class.


//
// Includes
//

// Begin local includes
#include <qryGProxy.h>

//
// Forward declarations
//

class sesGMdbProxy : public qryGProxy
{

public:

    // Constructor and destructor:

    sesGMdbProxy();
    ~sesGMdbProxy();

    QString MdbName();
    bool IsDirty();

private:

    // Copy constructor and operators with no definitions:
    sesGMdbProxy(const sesGMdbProxy&);
    sesGMdbProxy& operator=(const sesGMdbProxy&);
    int operator==(const sesGMdbProxy&) const;
    int operator!=(const sesGMdbProxy&) const;

};

#endif  // #ifdef sesGMdbProxy_h