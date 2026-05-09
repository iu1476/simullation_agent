#ifndef gtkGPartDisplayState_h
#define gtkGPartDisplayState_h

///////////////////////////////////////////////////////////////////////////////
//
// Description:
//
//    This class stores the GUI display state of all part-related objects.
//
//
// Includes
//

// Begin local includes

#include <QString>
#include <gtkCDisplayEnums.h>


//
// Class definition
//

class gtkGPartDisplayState
{
public:
    gtkGPartDisplayState()
        :   attribute(ON_MODULE),
            sectionAssignment(true),
            engineeringFeature(true),
            mesh(ON_MODULE),
            meshON(mesh),
            meshTechnique(ON_MODULE),
            referenceRep(ON_MODULE), referenceRepON(referenceRep)
    {
    }
    ~gtkGPartDisplayState() {}

    gtkCDisplayStateEnum  AttributeDisplay() const { return (attribute); }
    gtkCDisplayStateEnum ReferenceRep() const { return referenceRep; }
    gtkCDisplayStateEnum ReferenceRepDisplayON() const { return referenceRepON; }
    void SetAttributeDisplay(gtkCDisplayStateEnum state)
    {
        attribute = (state == OFF ? ON_MODULE : state);
    }

    bool SectionAssignmentDisplay() const { return (sectionAssignment); }
    void SetSectionAssignmentDisplay(bool val) { sectionAssignment = val; }

    bool EngineeringFeatureDisplay() const { return (engineeringFeature); }
    void SetEngineeringFeatureDisplay(bool val) { engineeringFeature = val; }

    gtkCDisplayStateEnum MeshDisplay() const { return mesh; }
    gtkCDisplayStateEnum MeshDisplayON() const { return meshON; }
    void SetMeshDisplay(gtkCDisplayStateEnum state) 
    {
        if (state != OFF) 
            meshON = state;
        mesh = state;
    }

    gtkCDisplayStateEnum MeshTechniqueDisplay() const { return meshTechnique; }
    
    void SetMeshTechniqueDisplay(gtkCDisplayStateEnum state) 
    {
        meshTechnique = state;
    }

    gtkCDisplayStateEnum MeshSeedsDisplay() const { return meshSeeds; }
    gtkCDisplayStateEnum MeshSeedsDisplayON() const { return meshSeedsON; }

    void SetMeshSeedsDisplay(gtkCDisplayStateEnum state)
    {
        if (state != OFF)
            meshSeedsON = state;
        meshSeeds = state;
    }

    void SetReferenceRep(gtkCDisplayStateEnum state) 
    {
        if (state != OFF)
            referenceRepON = state;
        referenceRep = state;
    }

private:

    gtkCDisplayStateEnum attribute; // 0, 0
    bool sectionAssignment; // 4
    bool engineeringFeature; // 5
    gtkCDisplayStateEnum mesh; // 8, 2
    gtkCDisplayStateEnum meshON; // 12, 3
    gtkCDisplayStateEnum meshTechnique; // 16, 4
    gtkCDisplayStateEnum referenceRep; // 20, 5
    gtkCDisplayStateEnum referenceRepON; // 24, 6
    gtkCDisplayStateEnum meshSeeds; // 28, 7
    gtkCDisplayStateEnum meshSeedsON; // 32, 4
};
#endif  // gtkGPartDisplayState_h