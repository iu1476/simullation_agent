/* -*- mode: c++ -*- */
#ifndef visKOdbDisplayIntObj_h
#define visKOdbDisplayIntObj_h

//
// Begin Local Includes
//
#include <visKDefaultOdbDisplayIntObj.h>
#include <rgnCResEnum.h>
#include <visCEnums.h>
#include <omuPrimStrDictionary.h>
#include <odiCVariableDesc.h>
#include <odmVariable.h>
#include <odmModel.h>
//
// SECTION: Forward declarations 
//

class odbFrame;
class odbFieldOutput;
class visKSceneState;
class visKSceneControl;
class odiCCategorySpec;
class odmModel;

//
// SECTION: Class definition
//

class visKOdbDisplayIntObj : public visKDefaultOdbDisplayIntObj
{
public:
    // DNOTE: It is possible to have an ODB display with no associated model.
    visKOdbDisplayIntObj(
        const omuShortcut&,
        smgScene*,
        const odmModel* model,
        bool
    );
    visKOdbDisplayIntObj(const visKOdbDisplayIntObj& copy);
    ~visKOdbDisplayIntObj();

    // used for dynamic typing.
    static const char* TypeName();

    // Methods on object
    omuPrimitive* SetDisplayGroup(omuArguments& args);
    omuPrimitive* SetFrame(omuArguments& args);
    omuPrimitive* SetPrimaryVariable(omuArguments& args);
    omuPrimitive* SetSymbolVariable(omuArguments& args);
    omuPrimitive* SetStatusVariable(omuArguments& args);
    omuPrimitive* SetPrimarySectionPoint(omuArguments& args);
    omuPrimitive* SetDeformedVariable(omuArguments& args);
    omuPrimitive* SetPlotMode(omuArguments& args);
    omuPrimitive* MoveCameraToCsys();
    omuPrimitive* CreateCut(omuArguments& args);

    omuPrimitive* SetValues(omuArguments&);

    // Member access methods
    omuPrimitive* GetFullName();
    omuPrimitive* GetCreationTime();
    omuPrimitive* GetModificationTime();
    omuPrimitive* GetFieldSteps(); // List of steps and field output frames
    omuPrimitive* GetFieldVariables(); // List of variables for current step/frame.
    omuPrimitive* GetModelVariableList(); // List of variables for all steps

    omuPrimitive* GetCurrentFrame(); // Current step and frame indices for viewport
    omuPrimitive* GetPrimaryVariable(); // Current variable for viewport
    omuPrimitive* GetPrimaryVariableLabel(); // Current variable label for viewport
    omuPrimitive* GetDeformedVariable(); // Current variable for viewport
    omuPrimitive* GetUseDeformed();
    omuPrimitive* GetSymbolVariable(); // Current variable for viewport
    omuPrimitive* GetStatusVariable(); // Current variable for viewport
    omuPrimitive* GetHistoryVariable();
    omuPrimitive* GetStatusMin();
    omuPrimitive* GetStatusMax();
    omuPrimitive* GetStatusInside();
    omuPrimitive* GetUseStatus();
    omuPrimitive* GetApplyStatusToUndef();
    omuPrimitive* GetNodeSets();
    omuPrimitive* GetElementSets();
    omuPrimitive* GetSurfaceSets();
    omuPrimitive* GetInternalNodeSets();
    omuPrimitive* GetInternalElementSets();
    omuPrimitive* GetInternalSurfaceSets();
    omuPrimitive* DisplayGroup();

    omuPrimitive* DisplayGroups();

    omuPrimitive* GetElementTypes();
    omuPrimitive* GetSectionAssignments();
    omuPrimitive* GetLayups();
    omuPrimitive* GetPlies();
    omuPrimitive* GetMaterialAssignments();

    omuPrimitive* Display();
    omuPrimitive* FirstFrame();
    omuPrimitive* PrevFrame();
    omuPrimitive* NextFrame();
    omuPrimitive* LastFrame();
    omuPrimitive* GetComplexFields();
    omuPrimitive* GetComplexHistory();
    omuPrimitive* GetCuts();
    omuPrimitive* GetFreeBodyOnOff();
    omuPrimitive* GetActiveFreeBodyNames();

    omuPrimitive* GetUseDefaultOpts();

    omuPrimitive* GetAllPlyLabels();

    //
    // Set methods
    //
    omuPrimitive* SetOdbDisplayAttributes(omuArguments& args);

    //  needed to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const;

    //utility
    static void ProcessFrameObj(const odbFieldOutput& fo, int& stepIndex, int& frameIndex, bool& userStepFlag);

    // inheritted method to modify command path to trigger query
    virtual QString CommandPath(const QString&, const QString&, omuArguments&) const;

    void SetIsLinking() { m_isLinking = true; }

private:
    const odmModel* m_model; // 592, 74

    // Utility methods
    omuPrimitive* GetSets(resSetTypeEnm setType);

    bool ValidateModel() const;

    void ProcessFieldVariableCmd(
        omuArguments& args,
        visKSceneState* sceneState,
        const odmVariableRef& currentSelection,
        const visCVariableTypeEnum variableType,
        odmVariableRef& variable, 
        bool optional, 
        bool req_refinement
    );

    odbFieldOutput AdoptOrphanField(odbFieldOutput& orphan);

    void SetSectionPoint(
        omuArguments&,
        const visCVariableTypeEnum
    );

    void SetSectionPoint(
        const omuPrimTuple&,
        const odiCCategoryDescMap&,
        odiCCategorySpec**& catSpecList,
        int& numCatSpec
    );


    void SetSectionPoint(
        const omuPrimStrDictionary&,
        const odiCCategoryDescMap&,
        const visCVariableTypeEnum,
        odiCCategorySpec**& catSpecList,
        int& numCatSpec
    );

    void SetPlySectionPoint(
        const QString&,
        const odiCCategoryDescMap&,
        const visCVariableTypeEnum,
        const visKSceneControl* control,
        odiCCategorySpec**& catSpecList,
        int& numCatSpec
    );

    void SetFrameFromIndex(int stepIndex,
        int frameIndex,
        bool userStepFlag,
        bool updateFlag);

    bool m_isLinking; // 600

};

#endif  // #ifdef visKOdbDisplayIntObj_h