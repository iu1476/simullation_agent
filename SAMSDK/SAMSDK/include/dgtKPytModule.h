/* -*- mode: c++ -*- */

#ifndef dgtKPytModule_h
#define dgtKPytModule_h

//
// Begin local includes
//
#include <dgbKPytModule.h>

//
// SECTION: Class definition
//

class dgtKPytModule : public dgbKPytModule
{
public:
    dgtKPytModule();
    ~dgtKPytModule();

    virtual void DefineConstants();

    omuPrimitive* PartElementLabelLeaf(omuArguments&);
    omuPrimitive* PartInstanceElementLabelLeaf(omuArguments&);
    omuPrimitive* PartElementSetLeaf(omuArguments&);
    omuPrimitive* PartInstanceElementSetLeaf(omuArguments&);

    omuPrimitive* PartNodeLabelLeaf(omuArguments&);
    omuPrimitive* PartInstanceNodeLabelLeaf(omuArguments&);
    omuPrimitive* PartNodeSetLeaf(omuArguments&);
    omuPrimitive* PartInstanceNodeSetLeaf(omuArguments&);

    omuPrimitive* PartSurfaceSetLeaf(omuArguments&);

    omuPrimitive* ModelElementLabelLeaf(omuArguments&);
    omuPrimitive* ModelNodeLabelLeaf(omuArguments&);

    omuPrimitive* ElementVarRangeLeaf(omuArguments& args);
    omuPrimitive* NodeVarRangeLeaf(omuArguments& args);
    omuPrimitive* SurfaceVarRangeLeaf(omuArguments& args);
    omuPrimitive* ElementTypeLeaf(omuArguments& args);
    omuPrimitive* ElementSectionLeaf(omuArguments& args);
    omuPrimitive* ElementLayupLeaf(omuArguments& args);
    omuPrimitive* ElementPlyLeaf(omuArguments& args);
    omuPrimitive* ElementMaterialLeaf(omuArguments& args);
    omuPrimitive* ElementPickLeaf(omuArguments& args);
    omuPrimitive* SurfacePickLeaf(omuArguments& args);
    omuPrimitive* EdgePickLeaf(omuArguments& args);
    omuPrimitive* NodePickLeaf(omuArguments& args);
    omuPrimitive* OdbCsysLeaf(omuArguments& args);
    omuPrimitive* UserCsysLeaf(omuArguments& args);
    omuPrimitive* PathLeaf(omuArguments& args);

    omuPrimitive* PartInstanceLeaf(omuArguments& args);

private:

    /////////////////
    // Hidden
    dgtKPytModule(const dgtKPytModule&);
    dgtKPytModule& operator=(const dgtKPytModule&);
};

#endif  // #ifdef dgtKPytModule_h