/* -*- mode: c++ -*- */
#ifndef odaInstanceIntObj_h
#define odaInstanceIntObj_h

//
// SECTION: System includes
//

//
// Begin Local Includes
//
#include <omuInterfaceObj.h>
#include <odbInstance.h>
#include <odaShortcut.h>


//
// SECTION: Forward declarations 
//


//
// SECTION: Class definition
//

class odaInstanceIntObj : public omuInterfaceObj
{
public:
    odaInstanceIntObj(
        const odaShortcut& sc,
        odbInstance& inst,
        odbInstance Obj = odbInstance(),
        bool orphaned = false
    );
    odaInstanceIntObj(const odaInstanceIntObj& copy);
    ~odaInstanceIntObj();

    // used for dynamic typing.
    static const char* TypeName();

    // Used for command processing.
    static const char* KeywordName();

    // Methods on object
    omuPrimitive* CreateElementSet(omuArguments& args);
    omuPrimitive* CreateNodeSet(omuArguments& args);
    omuPrimitive* CreateSurface(omuArguments& args);

    omuPrimitive* CreateElementSetFromLabels(omuArguments& args);
    omuPrimitive* CreateNodeSetFromLabels(omuArguments& args);
    omuPrimitive* CreateSurfaceFromLabels(omuArguments& args);
    omuPrimitive* CreateSurfaceFromSets(omuArguments& args);
    omuPrimitive* GetElementFromLabel(omuArguments& args) const;
    omuPrimitive* GetNodeFromLabel(omuArguments& args) const;
    omuPrimitive* CreateDatumCsysByThreePoints(omuArguments& args);
    omuPrimitive* AssignSection(omuArguments& args);
    omuPrimitive* AssignMaterialOrientation(omuArguments& args);
    omuPrimitive* AssignRebarOrientation(omuArguments& args);
    omuPrimitive* AssignBeamOrientation(omuArguments& args);
    omuPrimitive* CreateRigidBody(omuArguments& args);
    omuPrimitive* CreateAnalyticRigidSurf2DPlanar(omuArguments& args);
    omuPrimitive* CreateAnalyticRigidSurfExtrude(omuArguments& args);
    omuPrimitive* CreateAnalyticRigidSurfRevolve(omuArguments& args);

    // Member access methods
    omuPrimitive* GetName();
    omuPrimitive* GetEmbeddedSpace();
    omuPrimitive* GetType();

    omuPrimitive* GetNodeSetCont();
    omuPrimitive* GetElementSetCont();
    omuPrimitive* GetSurfaceCont();
    omuPrimitive* GetNodeCont();
    omuPrimitive* GetElementCont();
    omuPrimitive* GetSectionAssignments();
    omuPrimitive* GetMaterialOrientations();
    omuPrimitive* GetRebarOrientations();
    omuPrimitive* GetBeamOrientations();
    omuPrimitive* GetRigidBodies();
    omuPrimitive* GetAnalyticSurface();

    //  needed to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const;


    inline odbInstance instance() const { return constObject(); }

    odbInstance& theObject();
    const odbInstance& constObject() const;

    const omuShortcut& BaseShortcut() const { return shortcut; }

private:
    odaShortcut  shortcut; // 584
    odbInstance& _instanceRef; // 608
    odbInstance  _instanceObj; // 616
    bool _orphaned; // 1408
};

#endif  // #ifdef odaInstanceIntObj_h