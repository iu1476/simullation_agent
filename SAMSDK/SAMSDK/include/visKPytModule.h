/* -*- mode: c++ -*- */
#ifndef visKPytModule_h
#define visKPytModule_h

//
// Begin Local Includes
//
#include <pyoModule.h>

//
// SECTION: Forward Declarations
//

class omuPrimitive;
class visKViewFragment;
//
// SECTION: Class definition for visKPytModule
//

class visKPytModule : public pyoModule
{
public:
    visKPytModule();
    ~visKPytModule();

    virtual void DefineConstants();

    omuPrimitive* tmpOptionArg(omuArguments &args );
    omuPrimitive* odbPlyStackPlot(omuArguments &args );
    omuPrimitive* odbBeamProfilePlot(omuArguments &args );

    // Undocumented method for getting averaged field output data
    // for DDAM for ABAQUS.
    omuPrimitive* tmpAverageFieldOutputData(omuArguments &args );

protected:

private:
    visKViewFragment *viewFrag;    
};

#endif  // #ifdef visK_PytModule_h
