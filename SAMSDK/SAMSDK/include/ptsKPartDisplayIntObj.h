/* -*- mode: c++ -*- */
#ifndef ptsKPartDisplayIntObj_h
#define ptsKPartDisplayIntObj_h

//
// Begin Local Includes
//
#include <omuInterfaceObj.h>
#include <sesCDisplayOptions.h>

//
// Forward declarations 
//
class omuPrimitive;
class omuArgument;
class ptsKScene;

//
// Class definition
//

class ptsKPartDisplayIntObj : public  omuInterfaceObj
{
public:
    // Constructors, Destructor

    ptsKPartDisplayIntObj(const omuShortcut&, ptsKScene* scn);
    ptsKPartDisplayIntObj(const ptsKPartDisplayIntObj& copy);
    ~ptsKPartDisplayIntObj();

    virtual omuPrimWrapper* ConstGetWrapper() const;

    // Used for dynamic typing.
    static const char* TypeName();

    //
    // Overridden virtual copy constructor
    //
    virtual omuPrimitive* Copy() const;

    //////////////////////////////////////////////////////////////
    // Methods
    omuPrimitive* SetValues(omuArguments&);
    omuPrimitive* CreateCut(omuArguments&);

    //////////////////////////////////////////////////////////////
    // Member functions
    omuPrimitive* Mesh();
    omuPrimitive* EngineeringFeatures();

    omuPrimitive* GetRenderStyle();
    omuPrimitive* GetGeometryOptions();
    omuPrimitive* GetMeshOptions();
    omuPrimitive* GetCutOptions();
    omuPrimitive* GetCuts();
    omuPrimitive* GetEngineeringFeatureOptions();
    omuPrimitive* GetRenderBeamProfiles();
    omuPrimitive* GetBeamScaleFactor();
    omuPrimitive* GetBeamOrientation();
    omuPrimitive* GetRenderShellThickness();
    omuPrimitive* GetShellScaleFactor();
    omuPrimitive* GetCut();
    omuPrimitive* GetCutName();

    omuPrimitive* GetDisplayGroups();
    omuPrimitive* GetDisplayGroup();
    omuPrimitive* GetSectionAssignmentDisplay();

private:
    const sesCDisplayOptions& GetDisplayOptions() const;
    void SetDisplayOptions(const sesCDisplayOptions& dO);

    ptsKScene* scene;
};

#endif  // #ifdef ptsKPartDisplayIntObj_h