/* -*- mode: c++ -*- */
#ifndef sktKSpotProcedure_h
#define sktKSpotProcedure_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//
#include <gslPoint.h>
#include <sktKBaseProcedure.h>

//
// Constants
//

//
// Forward declare 
//
class sktKPointStep;

//
// Class definition
//

class sktKSpotProcedure : public sktKBaseProcedure
{
public:
    // Constructors, Destructor

    sktKSpotProcedure();
    ~sktKSpotProcedure();

protected:
    //
    // Required virtuals from the base class.
    //
    void InstallHook(const omuPrimitive*);
    void StepTerminatedHook(const modCStep&);

private:
    sktKPointStep* s1;

    //  variables to be set in step 
    gslPoint point1;    // 1st point 
};


#endif  // #ifdef sktKSpotProcedure_h