/* -*- mode: c++ -*- */
#ifndef odaPartIntObj_h
#define odaPartIntObj_h

//
// SECTION: System includes
//

//
// Begin Local Includes
//
#include <omuInterfaceObj.h>
#include <odbPart.h>
#include <odaShortcut.h>
#include <odaInstanceIntObj.h>

//
// SECTION: Forward declarations 
//


//
// SECTION: Class definition
//

class odaPartIntObj : public omuInterfaceObj
{
public:
    odaPartIntObj(const odaShortcut&, odbPart&);
    odaPartIntObj(const odaPartIntObj& copy);
    ~odaPartIntObj();

    // used for dynamic typing.
    static const char* TypeName();

    // Used for command processing.
    static const char* KeywordName();

    // Methods on object
    omuPrimitive* AddNodes(omuArguments& args);
    omuPrimitive* AddElements(omuArguments& args);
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


    inline odbPart& part() { return _part; }
    inline odbPart& constPart() const { return _part; }
    const omuShortcut& BaseShortcut() const { return shortcut; }

private:
    odbPart& _part;
    odaShortcut shortcut;
};


#endif  // #ifdef odaPartIntObj_h