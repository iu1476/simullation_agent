/* -*- mode: c++ -*- */
#ifndef asoKAssemblyDisplayIntObj_h
#define asoKAssemblyDisplayIntObj_h

//
// Begin Local Includes
//
#include <omuInterfaceObj.h>
#include <sesCDisplayOptions.h>

#include <g3dColor.h>
#include <cowList.T>
#include <cowListInt.h>
#include <cowListDouble.h>
#include <cowMapInt2Double.h>
//
// Forward declarations
//
class omuPrimitive;
class omuArguments;
class asoKScene;

//
// Class definition
//

struct Range
{
	float from_value = 0.0f;
	float to_value = 0.0f;
};

class asoKAssemblyDisplayIntObj : public omuInterfaceObj
{
public:
    // Constructors, Destructor

    asoKAssemblyDisplayIntObj(const omuShortcut&, asoKScene* scn);
    asoKAssemblyDisplayIntObj(const asoKAssemblyDisplayIntObj& copy);
    ~asoKAssemblyDisplayIntObj();

    virtual omuPrimWrapper* ConstGetWrapper() const;

    // Used for dynamic typing.
    static const char* TypeName();

    //
    // Overridden virtual copy constructor
    //
    omuPrimitive* Copy() const;

    //////////////////////////////////////////////////////////////
    // Member functions
    omuPrimitive* VisibleInstances();
    omuPrimitive* Step();
    omuPrimitive* GetRenderStyle();
    omuPrimitive* Mesh();
    omuPrimitive* AdaptiveMeshConstraints();
    omuPrimitive* Loads();
    omuPrimitive* BCs();
    omuPrimitive* Interactions();
    omuPrimitive* Constraints();
    omuPrimitive* Connectors();
    omuPrimitive* Fields();
    omuPrimitive* EngineeringFeatures();
    omuPrimitive* CnxEndPts();
    omuPrimitive* CnxAxes();
    omuPrimitive* CnxLabels();
    omuPrimitive* CnxTags();

    omuPrimitive* GetGeometryOptions();
    omuPrimitive* GetMeshOptions();
    omuPrimitive* GetSymbolOptions();
    omuPrimitive* GetInteractionOptions();
    omuPrimitive* GetConstraintOptions();
    omuPrimitive* GetLoadOptions();
    omuPrimitive* GetBCOptions();
    omuPrimitive* GetFieldOptions();
    omuPrimitive* GetEngineeringFeatureOptions();
    omuPrimitive* GetAdaptiveMeshConstraintOptions();

    omuPrimitive* GetCutOptions();
    omuPrimitive* GetCuts();
    omuPrimitive* GetCut();
    omuPrimitive* GetCutName();

    omuPrimitive* GetRenderBeamProfiles();
    omuPrimitive* GetBeamScaleFactor();

    omuPrimitive* GetRenderShellThickness();
    omuPrimitive* GetShellScaleFactor();

    omuPrimitive* GetDisplayGroups();
    omuPrimitive* GetDisplayGroup();

    //////////////////////////////////////////////////////////////
    // Method functions
    omuPrimitive* SetValues(omuArguments&);
    omuPrimitive* CreateCut(omuArguments&);

	omuPrimitive* clearContour(omuArguments&);
	omuPrimitive* DisplayLoadContour(omuArguments& args);
	void setContour(cowMapInt2Double& valueMap, const cowListInt& instanceId, cowList<g3dColor>& colorMap, const cowList<Range>& allRange, float& minValue, float& maxValue);
private:
    void ReadArguments(omuArguments&, omuPrimTuple&, sesCDisplayOptions&);

    const sesCDisplayOptions& GetDisplayOptions() const;
    void SetDisplayOptions(const sesCDisplayOptions& dO);
    cowListString GetInstanceNames() const;

    void LoadModules(const sesCDisplayOptions& dO);

    asoKScene* scene;
};

#endif  // #ifdef asoKAssemblyDisplayIntObj_h