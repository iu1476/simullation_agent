/* -*- mode: c++ -*- */
#ifndef rgnKEditElementSetProc_h
#define rgnKEditElementSetProc_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//
#include <rgnKRegionProc.h>

//
// Constants
//
class pslPickStep;
class modCErrorStep;
class rgnKPickDialogStep;
class rgnKDialogStep;

//
// Class definition
//

class rgnKEditElementSetProc : public rgnKRegionProc
{
public:
    // Constructors, Destructor

    rgnKEditElementSetProc();
    ~rgnKEditElementSetProc();

protected:
    void InstallHook(const omuPrimitive*);
    void StepTerminatedHook(const modCStep&);

private:
    // Steps
    pslPickStep* pickElemStep; // 1928, 241
    modCErrorStep* errorStep; // 1936, 242
	rgnKPickDialogStep* pickStep;
	QString value;
};

#endif  // #ifdef rgnKEditElementSetProc_h