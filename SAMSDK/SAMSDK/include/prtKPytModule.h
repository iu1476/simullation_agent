/* -*- mode: c++ -*- */
#ifndef prtKPytModule_h
#define prtKPytModule_h

//
// Begin Local Includes
//
#include <pyoModule.h>

//
// Forward Declarations
//
class repKRepairFragment;
class omuPrimitive;
class omuArguments;

//
// Class definition
//

class prtKPytModule : public pyoModule
{
public:
    // Constructors, Destructor

    prtKPytModule();
    ~prtKPytModule();

    virtual void DefineConstants();
    omuPrimitive* MappingCurve(omuArguments&);
    omuPrimitive* LoftSection(omuArguments&);

    omuPrimitive* LeafFromInstElemLabels(omuArguments&);
    omuPrimitive* LeafFromInstNodeLabels(omuArguments&);

    /// prints the total number of gml_GeometricModel objects in current session
    omuPrimitive* PrintNumberOfGMs(omuArguments&);

    /// prints the total number of gme_Mesh objects in current session    
    omuPrimitive* PrintNumberOfMeshes(omuArguments&);

private:
    repKRepairFragment* repFrag;
};


#endif  // #ifdef prtKPytModule_h