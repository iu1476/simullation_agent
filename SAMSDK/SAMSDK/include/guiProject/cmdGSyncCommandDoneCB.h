/* -*- mode: c++ -*- */
#ifndef cmdGSyncCommandDoneCB_h
#define cmdGSyncCommandDoneCB_h

//
// forward declarations
//

//
// Begin local includes
//
#include <cmdGCommandDoneCB.h>

//
// class definition
//

class cmdGSyncCommandDoneCB : public cmdGCommandDoneCB
{
    friend class cmdGKerClient;

    // Class Interface:   
public:
    cmdGSyncCommandDoneCB(uint*);

    virtual ~cmdGSyncCommandDoneCB();

    virtual void cmdContinue();

private:
    uint* retCode;
};
#endif  // #ifdef cmdGSyncCommandDoneCB_h