/* -*- mode: c++ -*- */
#ifndef gtkKDisplayProcedure_h
#define gtkKDisplayProcedure_h

//
// Begin Local Includes
//
#include <modCProcedure.h>
#include <gtkCDisplayEnums.h>

//
// Class definition
//

class modCStrategy;
class modCStep;
class smgSceneManagerRole;

class gtkKDisplayProcedure : public modCProcedure
{
public:
    virtual ~gtkKDisplayProcedure();
    gtkKDisplayProcedure(DisplayEnum);

protected:
    //
    // Required virtuals from the base class.
    //
    void InstallHook(const omuPrimitive*);
    void StepTerminatedHook(const modCStep&);

private:

    DisplayEnum displaymode; // 1840

    smgSceneManagerRole& scenemr; // 1848
};

#endif  // #ifdef gtkKDisplayProcedure_h