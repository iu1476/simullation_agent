/* -*- mode: c++ -*- */
#ifndef rgnKEditNodeSetProc_h
#define rgnKEditNodeSetProc_h

//
// Begin Local Includes
//
#include <rgnKRegionProc.h>

//
// Forward Declarations
//
class pslPickStep;
class modCErrorStep;
class rgnKPickDialogStep;
class rgnKDialogStep;

//
// Class definition
//

class rgnKEditNodeSetProc : public rgnKRegionProc
{
public:
    // Constructors, Destructor
    rgnKEditNodeSetProc();
    virtual ~rgnKEditNodeSetProc();

protected:
    void InstallHook(const omuPrimitive*);
    void StepTerminatedHook(const modCStep&);

private:
    pslPickStep* pickNodeStep; // 1928, 241
    modCErrorStep* errorStep; // 1936, 242
	rgnKPickDialogStep* pickStep;
	QString value;
};

#endif  // #ifdef rgnKEditNodeSetProc_h