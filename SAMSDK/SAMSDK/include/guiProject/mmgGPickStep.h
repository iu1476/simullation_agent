/* -*- mode: c++ -*- */
#ifndef mmgGPickStep_h
#define mmgGPickStep_h


//
// Begin Local Includes
//
#define POINT MS_POINT
#define POINTS MS_POINTS
#include <mmgGStep.h>
#include <modCStepReceiver.h>
#include <mmgGProcedure.h>
#undef POINT
#undef POINTS
#undef PLANES

//
// Forward Declarations
//
class modCPickStep;
class sesCPickGC;
class SAMTupleKeyword;
class SAMObjectKeyword;

/*
 * Flags for pickable entities (deprecated and replaced by the flags
 * defined within the class definition).
 * Note: C-style comment is used to exclude this enum from auto-generated
 *       documentation.
 */
enum
{
    VERTICES = 0x00000001,        ///< Allow vertices to be picked.
    EDGES = 0x00000002,        ///< Allow edges to be picked.
    FACES = 0x00000004,        ///< Allow faces to be picked.
    CELLS = 0x00000008,        ///< Allow cells to be picked.
    ELEMENT_EDGES = 0x00000040,        ///< Allow element edges to be picked.
    ELEMENT_FACES = 0x00000080,        ///< Allow element faces to be picked.
    NODES = 0x00000100,        ///< Allow nodes to be picked.
    ELEMENTS = 0x00000200,        ///< Allow elements to be picked.
    INSTANCES = 0x00000400,        ///< Allow part instances in the model database to be picked.
    MAX_DIMENSION = 0x00000800,        ///< Allow picking only objects of the highest dimension (1D, 2D, 3D).
    REFERENCE_POINTS = 0x00001000,        ///< Allow reference points to be picked.
    INTERESTING_POINTS = 0x00002000,        ///< Allow interesting points to be picked.
    DATUM_POINTS = 0x00004000,        ///< Allow datum points to be picked.
    DATUM_AXES = 0x00008000,        ///< Allow datum axes to be picked.
    DATUM_PLANES = 0x00010000,        ///< Allow datsum planes be picked.
    DATUM_CSYS = 0x00020000,        ///< Allow datum CSYS's to be picked.
    REMOVABLE_EDGES = 0x00040000,        ///< Allow edges to be removed from face selections.
    FEATURES = 0x00080000,        ///< Allow features to be picked.
    SKETCH_VERTICES = 0x00100000,        ///< Allow sketch vertices to be picked.
    SKETCH_GEOMETRIES = 0x00200000,        ///< Allow sketch geometries to be picked.
    SKETCH_DIMENSIONS = 0x00400000,        ///< Allow sketch dimensions to be picked.
    SKETCH_CONSTRAINTS = 0x00800000,        ///< Allow sketch constraints to be picked.
    SKETCH_COORDINATES = 0x01000000,        ///< Allow sketch coordinates to be picked must add keyin.
    POINTS = (VERTICES | NODES | DATUM_POINTS | REFERENCE_POINTS | INTERESTING_POINTS),  ///< Allow all types of points to be picked.
    LINES = (EDGES | ELEMENT_EDGES | DATUM_AXES),    ///< Allow all types of lines to be picked.
    PLANES = (FACES | ELEMENT_FACES | DATUM_PLANES),  ///< Allow all types of planes to be picked.
    XY_COORDINATE = 0x10000000,
    XY_POINT = 0x20000000
};

/*
 * Flags for the number of entities to pick (deprecated and replaced by
 * the flags defined within the class definition).
 * Note: Use C-style comment to exclude this enum from auto-generated
 *       documentation.
 */
enum
{
    ONE,   ///< Allow only one entity to be picked.
    MANY   ///< Allow one or more entities to be picked.
};

/*
 * Flags for the command sequence style of the picked items (deprecated
 * and replaced by the flags defined within the class definition).
 * Note: C-style comment is used to exclude this enum from auto-generated
 *       documentation.
 */
enum 
{
    TUPLE,  ///< Specify pick as a comma separated tuple of single items.
    ARRAY   ///< Specify pick as a plus separated sequence items
};

/*
 * Flags for refining pickable entities (deprecated and replaced by the
 * flags defined within the class definition).
 * Note: C-style comment is used to exclude this enum from auto-generated
 *       documentation.
 */
enum 
{
    STRAIGHT = 0x00000001,   ///< Allow only straight entities to be picked.
    WIRE = 0x00000002,   ///< Allow only wire entities to be picked.
    PLANAR = 0x00000004,   ///< Allow only planar entities to be picked.
    CONICAL = 0x00000008,   ///< Allow only conical entities to be picked.
    SHELL = 0x00000010,   ///< Allow only shell entities to be picked.
    ORPHAN_MESH = 0x00000020,   ///< Allow only orphan mesh entities to be picked.
    SOLID = 0x00000040,   ///< Allow only solid entities to be picked.
    GEOMETRY = 0x00000080,   ///< Allow only geometry entities to be picked.
    POINT = 0x00000100,   ///< Allow only point entities to be picked.
    BACKGROUND = 0x00000200,   ///< Allow only background entities to be picked while sketching.
    FOREGROUND = 0x00000400,   ///< Allow only sketch entities to be picked.
    VERTICAL = 0x00000800,   ///< Allow only vertical geometric sketch entities to be picked.
    HORIZONTAL = 0x00001000,   ///< Allow only horizontal geometric sketch entities to be picked.
    CONSTRUCTION = 0x00002000,   ///< Allow only construction sketch entities to be picked.
    NO_CONSTRUCTION = 0x00004000,   ///< Allow only non-construction geometric sketch entities to be picked.
    SPOT = 0x00008000,   ///< Allow only spot sketch entities to be picked.
    CIRCULAR = 0x00010000,   ///< Allow only circular sketch entities to be picked.
    INTERIOR = 0x00020000,   ///< Allow only interior entities to be picked.
    EXTERIOR = 0x00040000    ///< Allow only exterior entities to be picked.
};

//
// Class definition
//

/**
 *  This class is used to provide pick steps in GUI procedures.
 */
class mmgGPickStep : public mmgGStep, public modCStepReceiver
{
public:
    /// Flags for pickable entities.
    enum pickTypeEnum {
        VERTICES = 0x00000001,        ///< Allow vertices to be picked.
        EDGES = 0x00000002,        ///< Allow edges to be picked.
        FACES = 0x00000004,        ///< Allow faces to be picked.
        CELLS = 0x00000008,        ///< Allow cells to be picked.
        STRINGERS = 0x00000010,        ///< Allow stringers to be picked.
        SKINS = 0x00000020,        ///< Allow skins to be picked.
        ELEMENT_EDGES = 0x00000040,        ///< Allow element edges to be picked.
        ELEMENT_FACES = 0x00000080,        ///< Allow element faces to be picked.
        NODES = 0x00000100,        ///< Allow nodes to be picked.
        ELEMENTS = 0x00000200,        ///< Allow elements to be picked.
        INSTANCES = 0x00000400,        ///< Allow part instances in the model database to be picked.
        MAX_DIMENSION = 0x00000800,        ///< Allow picking only objects of the highest dimension (1D, 2D, 3D).
        REFERENCE_POINTS = 0x00001000,        ///< Allow reference points to be picked.
        INTERESTING_POINTS = 0x00002000,        ///< Allow interesting points to be picked.
        DATUM_POINTS = 0x00004000,        ///< Allow datum points to be picked.
        DATUM_AXES = 0x00008000,        ///< Allow datum axes to be picked.
        DATUM_PLANES = 0x00010000,        ///< Allow datsum planes be picked.
        DATUM_CSYS = 0x00020000,        ///< Allow datum CSYS's to be picked.
        REMOVABLE_EDGES = 0x00040000,        ///< Allow edges to be removed from face selections.
        FEATURES = 0x00080000,        ///< Allow features to be picked.
        SKETCH_VERTICES = 0x00100000,        ///< Allow sketch vertices to be picked.
        SKETCH_GEOMETRIES = 0x00200000,        ///< Allow sketch geometries to be picked.
        SKETCH_DIMENSIONS = 0x00400000,        ///< Allow sketch dimensions to be picked.
        SKETCH_CONSTRAINTS = 0x00800000,        ///< Allow sketch constraints to be picked.
        SKETCH_COORDINATES = 0x01000000,        ///< Allow sketch coordinates to be picked must add keyin.
        SKIN_ELEMENTS = 0x02000000,        ///< Allow elements on skins to be picked.
        STRINGER_ELEMENTS = 0x04000000,        ///< Allow elements on stringers to be picked.
        POINTS = (VERTICES | NODES | DATUM_POINTS | REFERENCE_POINTS | INTERESTING_POINTS),  ///< Allow all types of points to be picked.
        LINES = (EDGES | ELEMENT_EDGES | DATUM_AXES | STRINGERS),    ///< Allow all types of lines to be picked.
        PLANES = (FACES | ELEMENT_FACES | DATUM_PLANES | SKINS),  ///< Allow all types of planes to be picked.
        XY_COORDINATE = 0x10000000,
        XY_POINT = 0x20000000
    };

    /// Flags for the number of entities to pick.
    enum pickAmountEnum
    {
        ONE,   ///< Allow only one entity to be picked.
        MANY   ///< Allow one or more entities to be picked.
    };

    /// Flags for the command sequence style of the picked items.
    enum sequenceStyleEnum {
        TUPLE,  ///< Specify pick as a comma separated tuple of single items.
        ARRAY   ///< Specify pick as a plus separated sequence items
    };

    /// Flags for refining pickable entities.
    enum pickRefinementEnum 
    {
        STRAIGHT = 0x00000001,   ///< Allow only straight entities to be picked.
        WIRE = 0x00000002,   ///< Allow only wire entities to be picked.
        PLANAR = 0x00000004,   ///< Allow only planar entities to be picked.
        CONICAL = 0x00000008,   ///< Allow only conical entities to be picked.
        SHELL = 0x00000010,   ///< Allow only shell entities to be picked.
        ORPHAN_MESH = 0x00000020,   ///< Allow only orphan mesh entities to be picked.
        SOLID = 0x00000040,   ///< Allow only solid entities to be picked.
        GEOMETRY = 0x00000080,   ///< Allow only geometry entities to be picked.
        POINT = 0x00000100,   ///< Allow only point entities to be picked.
        BACKGROUND = 0x00000200,   ///< Allow only background entities to be picked while sketching.
        FOREGROUND = 0x00000400,   ///< Allow only sketch entities to be picked.
        VERTICAL = 0x00000800,   ///< Allow only vertical geometric sketch entities to be picked.
        HORIZONTAL = 0x00001000,   ///< Allow only horizontal geometric sketch entities to be picked.
        CONSTRUCTION = 0x00002000,   ///< Allow only construction sketch entities to be picked.
        NO_CONSTRUCTION = 0x00004000,   ///< Allow only non-construction geometric sketch entities to be picked.
        SPOT = 0x00008000,   ///< Allow only spot sketch entities to be picked.
        CIRCULAR = 0x00010000,   ///< Allow only circular sketch entities to be picked.
        INTERIOR = 0x00020000,   ///< Allow only interior entities to be picked.
        EXTERIOR = 0x00040000    ///< Allow only exterior entities to be picked.
    };

    /// Constructor.
    mmgGPickStep(
        mmgGProcedure* owner,                 ///< Procedure creating the step.
        SAMObjectKeyword* keyword,             ///< Object kwd containing pick variable. Part of SAMGuiCommand.
        const QString& prompt,              ///< Step's prompt displayed in prompt area.
        uint entitiesToPick,                 ///< Type of entities to pick.
        pickAmountEnum numberToPick = ONE,     ///< How many entities to pick.
        const int highlightLevel = 1,          ///< Highlight level.
        sequenceStyleEnum sequenceStyle = ARRAY  ///< Sequence style of picked variables in the command.
    );

    ///Destructor.
    virtual ~mmgGPickStep();

    void StepTerminated(const  modCStep&);
    void StepAbort(const  modCStep&);
    void StepValueChanged(const  modCStep&);
    virtual void SuspendOption();
    virtual void ResumeOption();
    virtual void EndMode();
    virtual bool  FirstStep(const  modCStep&);

    /// Sets the refinements to be used when picking edges.
    ///< Refinement flag.
    void setEdgeRefinements(uint refinement);

    /// Sets the refinements to be used when picking faces.
    ///< Refinement flag.
    void setFaceRefinements(uint refinement);

    /// Sets the refinements to be used when picking nodes.
    void setNodeRefinements(uint refinement);

    /// Sets the refinements to be used when picking elements.
    void setElementRefinements(uint refinement);

    /// Sets the refinements to be used when picking element edges.
    void setElementEdgeRefinements(uint refinement);

    /// Sets the refinements to be used when picking element faces.
    void setElementFaceRefinements(uint refinement);

    /// Sets the refinements to be used when picking instances.
    void setInstanceRefinements(uint refinement);

    /// Sets the refinements to be used when picking sketches.
    void setSketchRefinements(uint refinement);

    /// Sets the refinements to be used when picking xy objects
    void setXyRefinements(uint refinement);

    /// Allows the picking of prior selections (from prior pick steps of the procedure).
    void allowRepeatedSelections(bool value = true);

    /// Adds a geometry set to the step's selections.
    void addGeometrySetSelection(const QString& name);

    /// Adds a node set to the step's selections.
    ///< Name of set.
    void addNodeSetSelection(const QString& name);

    /// Adds an element set to the step's selections.
    void addElementSetSelection(const QString& name);

    /// Adds a surface to the step's selections.
    void addSurfaceSelection(const QString& name);

    /// Creates a textfield on the prompt line as an alternative method of specifying a point.
    void addPointKeyIn(SAMTupleKeyword* keyword);

    /// Called to execute the steps returned by getFirstStep and getNextStep.
    virtual void onExecute();

    /// Called when the step is cancelled.
    virtual void onCancel();

    /// Called when the step is suspended.
    virtual void onSuspend();

    /// Called when the step is resumed.
    virtual void onResume();

    /// Allows a step to reset any of its data (if needed) when looping.
    virtual void reset();

    /// Returns a string spedifying the type of the step.
    virtual char* getType();

protected:
    modCPickStep* m_pickStep;
    bool                m_firstTime;
    bool                m_executingLoopStep;
    bool                m_pickSketchCoords;
    sesCPickGC* m_pickGC;
    SAMTupleKeyword* m_pointKeyword;
    SAMObjectKeyword* m_pickKw;
    sequenceStyleEnum   m_pickStyle;
    int               m_numTypes;
    pickAmountEnum      m_numToPick;

private:
    // Helper Functions
    void GetElemFaceEdgeVarList(
        const cowListString& tempVars,
        cowListString& elemFaceEdgeVarList
    );

    QString CreateCommandSeq(
        const QString& varName,
        int* ids,
        int numSel,
        const cowListString& elemFaceEdgeVarList
    );

    // Intentionally suppress generation of copy constructor and
    // assignment operator.
    mmgGPickStep(const mmgGPickStep&);
    mmgGPickStep& operator=(const mmgGPickStep&);
};

#endif  // #ifdef mmgGPickStep