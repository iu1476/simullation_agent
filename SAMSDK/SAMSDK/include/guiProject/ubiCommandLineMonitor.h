/* -*- mode: c++ -*- */
#ifndef ubiCommandLineMonitor_h
#define ubiCommandLineMonitor_h


//
// Forward Definitions
//

//
// Begin local includes
//
#include <cmdGCommandDoneCB.h>

//
// Class definition
//

class ubiCommandLineMonitor : public cmdGCommandDoneCB
{
public:
    ubiCommandLineMonitor();
    ~ubiCommandLineMonitor();
    void cmdContinue();

};

#endif // ubiCommandLineMonitor_h