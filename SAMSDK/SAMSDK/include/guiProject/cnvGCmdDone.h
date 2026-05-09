/* -*- mode: c++ -*- */
#ifndef cnvGCmdDone_h
#define cnvGCmdDone_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin local includes
//

#include <cmdGCommandDoneCB.h>
#include <cnvGCanvasRole.h>

//
// forward declarations
//

typedef void (cnvGCanvasRole::* cnvMP)(bool);

//
// class definition
//

class cnvGCmdDone : public cmdGCommandDoneCB
{
public:
    cnvGCmdDone(cnvGCanvasRole*, cnvMP);
    void cmdContinue();
    ~cnvGCmdDone();

private:
    cnvGCanvasRole* cr;
    cnvMP cnvCB;
};

#endif  // #ifdef cnvGCmdDone_h