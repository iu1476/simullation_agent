#ifndef gtkGAssemblyDisplayState_h
#define gtkGAssemblyDisplayState_h

// Begin local includes
#include <QString>
#include <gtkCDisplayEnums.h>

//
// Class definition
//

class gtkGAssemblyDisplayState
{
public:
    gtkGAssemblyDisplayState()
        :   mesh(ON_MODULE), 
            meshON(ON_MODULE),
            attribute(ON_MODULE),
            meshTechnique(ON_MODULE),
            referenceRep(OFF),
            meshSeeds(OFF),
            meshSeedsON(ON_MODULE),
            load(true), 
            bc(true), 
            field(true), 
            interaction(true),
            constraint(true), 
            task(true),
            geometricRestriction(true),
            stopCondition(true),
            connector(true),
            cnxEndPts(true),
            cnxAxes(true),
            cnxLabels(true),
            cnxTags(false),
            engineeringFeature(true),
            adaptiveMeshConstraint(true)
    {

    }
    ~gtkGAssemblyDisplayState() {}

    QString StepName() const { return (stepName); }
    QString TaskName() const { return (taskName); }

    gtkCDisplayStateEnum MeshDisplay() const { return (mesh); }
    gtkCDisplayStateEnum MeshDisplayON() const { return (meshON); }
    gtkCDisplayStateEnum AttributeDisplay() const { return (attribute); }
    gtkCDisplayStateEnum MeshTechniqueDisplay() const { return (meshTechnique); }
    gtkCDisplayStateEnum ReferenceRep() const { return referenceRep; }
    gtkCDisplayStateEnum MeshSeedsDisplay() const { return meshSeeds; }
    gtkCDisplayStateEnum MeshSeedsDisplayON() const { return meshSeeds; }

    bool LoadDisplay() const { return (load); }
    bool BCDisplay() const { return (bc); }
    bool InteractionDisplay() const { return (interaction); }
    bool FieldDisplay() const { return (field); }
    bool TaskDisplay() const { return (task); }
    bool GeometricRestrictionDisplay() const { return (geometricRestriction); }
    bool StopConditionDisplay() const { return (stopCondition); }
    bool ConstraintDisplay() const { return (constraint); }
    bool ConnectorDisplay() const { return (connector); }
    bool EngineeringFeatureDisplay() const { return (engineeringFeature); }
    bool AdaptiveMeshConstraintDisplay() const { return (adaptiveMeshConstraint); }
    bool CnxEndPtsDisplay() const { return (cnxEndPts); }
    bool CnxAxesDisplay() const { return (cnxAxes); }
    bool CnxLabelsDisplay() const { return (cnxLabels); }
    bool CnxTagsDisplay() const { return (cnxTags); }

    void SetStepName(const QString& name) { stepName = name; }
    void SetTaskName(const QString& name) { taskName = name; }

    void SetMeshDisplay(gtkCDisplayStateEnum state) 
    {
        if (state != OFF) 
            meshON = state;
        mesh = state;
    }

    void SetAttributeDisplay(gtkCDisplayStateEnum state)
    {
        attribute = (state == OFF ? ON_MODULE : state);
    }

    void SetMeshTechniqueDisplay(gtkCDisplayStateEnum state)
    {
        meshTechnique = state;
    }

    void SetReferenceRep(gtkCDisplayStateEnum state)
    {
        referenceRep = state;
    }

    void SetMeshSeedsDisplay(gtkCDisplayStateEnum state)
    {
        meshSeeds = state;
        if (state)
            meshSeedsON = state;
    }

    void SetLoadDisplay(bool val) { load = val; }
    void SetBCDisplay(bool val) { bc = val; }
    void SetFieldDisplay(bool val) { field = val; }
    void SetInteractionDisplay(bool val) { interaction = val; }
    void SetConstraintDisplay(bool val) { constraint = val; }
    void SetTaskDisplay(bool val) { task = val; }
    void SetGeometricRestrictionDisplay(bool val) { geometricRestriction = val; }
    void SetStopConditionDisplay(bool val) { stopCondition = val; }
    void SetConnectorDisplay(bool val) { connector = val; }
    void SetEnggFtrDisplay(bool val) { engineeringFeature = val; }
    void SetAdaptiveMeshConstraintDisplay(bool val) { adaptiveMeshConstraint = val; }
    void SetCnxEndPtsDisplay(bool val) { cnxEndPts = val; }
    void SetCnxAxesDisplay(bool val) { cnxAxes = val; }
    void SetCnxLabelsDisplay(bool val) { cnxLabels = val; }
    void SetCnxTagsDisplay(bool val) { cnxTags = val; }

private:

    QString stepName; // 0, 0; 8, 1
    QString taskName; // 16, 2; 24, 3
    gtkCDisplayStateEnum mesh; // 32, 8
    gtkCDisplayStateEnum meshON; // 36, 9
    gtkCDisplayStateEnum attribute; // 40, 10
    gtkCDisplayStateEnum meshTechnique; // 44, 11
    gtkCDisplayStateEnum referenceRep; // 48, 12
    gtkCDisplayStateEnum meshSeeds; // 52, 13
    gtkCDisplayStateEnum meshSeedsON; // 56, 14
    bool load; // 60
    bool bc; // 61
    bool interaction; // 62
    bool field; // 63
    bool constraint; // 64
    bool task; // 65
    bool geometricRestriction; // 66
    bool stopCondition; // 67
    bool connector; // 68
    bool cnxEndPts; // 69
    bool cnxAxes; // 70
    bool cnxLabels; // 71
    bool cnxTags; // 72
    bool engineeringFeature; // 73
    bool adaptiveMeshConstraint; // 74
};

#endif  // gtkGAssemblyDisplayState_h