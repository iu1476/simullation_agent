/* -*- mode: c++ -*- */
#ifndef modGModeCmdDone_h
#define modGModeCmdDone_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin local includes
//

#include <cmdGCommandDoneCB.h>
#include <modGMode.h>

//
// forward declarations
//

typedef void (modGMode::* modeMP)();

//
// class definition
//

class modGModeCmdDone : public cmdGCommandDoneCB
{
public:
    modGModeCmdDone(modGMode*, modeMP);
    void cmdContinue();
    ~modGModeCmdDone();

private:
    modGMode* mode; // 32, 4
    modeMP modeCB; // 40, 5
};

#endif  // #ifdef modGModeCmdDone_h