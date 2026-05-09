/* -*- mode: c++ -*- */
#ifndef odaRootAssyIntObj_h
#define odaRootAssyIntObj_h

//
// SECTION: System includes
//

//
// Begin Local Includes
//
#include <omuInterfaceObj.h>
#include <odbAssembly.h>
#include <odaShortcut.h>

//
// SECTION: Class definition
//

class odaRootAssyIntObj : public omuInterfaceObj
{
public:
    odaRootAssyIntObj(
        const odaShortcut& sc,
        odbAssembly& ref,
        odbAssembly a = odbAssembly(),
        bool orphaned = false
    );

    odaRootAssyIntObj(const odaRootAssyIntObj& copy);
    ~odaRootAssyIntObj();

    // used for dynamic typing.
    static const char* TypeName();

    // Used for command processing.
    static const char* KeywordName();

    // Methoda on object
    omuPrimitive* CreateInstance(omuArguments& args);
    omuPrimitive* CreateDatumCsysByThreePoints(omuArguments& args);
    omuPrimitive* CreateDatumCsysByThreeNodes(omuArguments& args);
    omuPrimitive* CreateDatumCsysByThreeCircNodes(omuArguments& args);
    omuPrimitive* CreateDatumCsysBy6dofNode(omuArguments& args);
    omuPrimitive* CreateDatumCsys(omuArguments& args);
    omuPrimitive* DeleteDatumCsys(omuArguments& args);

    omuPrimitive* CreateNodeSet(omuArguments& args);
    omuPrimitive* CreateElementSet(omuArguments& args);
    omuPrimitive* CreateSurface(omuArguments& args);

    omuPrimitive* CreateNodeSetFromLabels(omuArguments& args);
    omuPrimitive* CreateElementSetFromLabels(omuArguments& args);
    omuPrimitive* CreateSurfaceFromLabels(omuArguments& args);
    omuPrimitive* CreateSurfaceFromSets(omuArguments& args);
    omuPrimitive* SectionAssignment(omuArguments& args);
    omuPrimitive* ConnectorOrientation(omuArguments& args);
    omuPrimitive* AddNodes(omuArguments& args);
    omuPrimitive* AddElements(omuArguments& args);
    omuPrimitive* CreateRigidBody(omuArguments& args);

    // Member access methoda
    omuPrimitive* GetName();
    omuPrimitive* GetInstances();
    omuPrimitive* GetDatumCsyses();
    omuPrimitive* GetNodeSetCont();
    omuPrimitive* GetElementSetCont();
    omuPrimitive* GetSurfaceCont();
    omuPrimitive* GetNodeCont();
    omuPrimitive* GetElementCont();
    omuPrimitive* GetSectionAssignments();
    omuPrimitive* GetConnectorOrientations();
    omuPrimitive* GetRigidBodies();
    omuPrimitive* GetPretensionSections();
    //  needed to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const;

    odbAssembly& theObject();
    const odbAssembly& constObject() const;

    const omuShortcut& BaseShortcut() const { return shortcut; }

    // inheritted method to modify command path to trigger query
    virtual QString CommandPath(
        const QString&,
        const QString&,
        omuArguments&
    ) const;

private:
    odbAssembly& assyRef; // 584, 73
    odbAssembly assyObj; // 592
    bool IsOrphaned; // 1432
    odaShortcut shortcut; // 1440
};

#endif  // #ifdef odaRootAssyIntObj_h