/* -*- mode: c++ -*- */
#ifndef rgnKSurfaceEditProc_h
#define rgnKSurfaceEditProc_h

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

//
// Class definition
//

class rgnKSurfaceEditProc : public rgnKRegionProc
{
public:
    // Constructors, Destructor

    rgnKSurfaceEditProc();
    ~rgnKSurfaceEditProc();

protected:
    void InstallHook(const omuPrimitive*);
    void StepTerminatedHook(const modCStep&);

private:
    // Steps
    pslPickStep* pickElemStep; // 1928, 241
    modCErrorStep* errorStep; // 1936, 242

};

#endif  // #ifdef rgnKSurfaceEditProc_h