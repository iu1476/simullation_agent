/* -*- mode: c++ -*- */
#ifndef dgpKPytModuleh
#define dgpKPytModuleh

//
// SECTION: System includes
//

//
// Begin local includes
//
#include <dgbKPytModule.h>

//
// SECTION: Class definition
//

class dgpKPytModule : public dgbKPytModule
{
public:
    dgpKPytModule();
    ~dgpKPytModule();

    virtual void DefineConstants();

    omuPrimitive* LeafFromInstance(omuArguments&);
    omuPrimitive* LeafFromGeometry(omuArguments& args);
    omuPrimitive* LeafFromDatums(omuArguments& args);
    omuPrimitive* LeafFromRefPts(omuArguments& args);
    omuPrimitive* LeafFromElementLabels(omuArguments& args);
    omuPrimitive* LeafFromInstElemLabels(omuArguments& args);
    omuPrimitive* LeafFromPartElemLabels(omuArguments& args);
    omuPrimitive* LeafFromNodeLabels(omuArguments& args);
    omuPrimitive* LeafFromInstNodeLabels(omuArguments& args);
    omuPrimitive* LeafFromPartNodeLabels(omuArguments& args);
    omuPrimitive* LeafFromSets(omuArguments& args);
    omuPrimitive* LeafFromSurfaceSets(omuArguments& args);

    void SetLeafFromInstanceFunc(omuInterfaceObj::methodFunc func)
    {
        leafFromInstanceFunc = func;
    }
    void SetLeafFromInstElemLabelFunc(omuInterfaceObj::methodFunc func)
    {
        leafFromInstElemLabelFunc = func;
    }
    void SetLeafFromInstNodeLabelFunc(omuInterfaceObj::methodFunc func)
    {
        leafFromInstNodeLabelFunc = func;
    }
    void SetLeafFromPartElemLabelFunc(omuInterfaceObj::methodFunc func)
    {
        leafFromPartElemLabelFunc = func;
    }
    void SetLeafFromPartNodeLabelFunc(omuInterfaceObj::methodFunc func)
    {
        leafFromPartNodeLabelFunc = func;
    }

private:
    // func ptr to get to asoKInstanceLeaf, asoKInstElemLabelLeaf
    omuInterfaceObj::methodFunc leafFromInstanceFunc;
    omuInterfaceObj::methodFunc leafFromInstElemLabelFunc;
    omuInterfaceObj::methodFunc leafFromInstNodeLabelFunc;
    omuInterfaceObj::methodFunc leafFromPartElemLabelFunc;
    omuInterfaceObj::methodFunc leafFromPartNodeLabelFunc;

    /////////////////
    // Hidden
    dgpKPytModule(const dgpKPytModule&);
    dgpKPytModule& operator=(const dgpKPytModule&);
};

#endif  // #ifdef dgpKPytModuleh