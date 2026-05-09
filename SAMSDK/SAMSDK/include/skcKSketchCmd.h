/* -*- mode: c++ -*- */
#ifndef skcKSketchCmd_h
#define skcKSketchCmd_h

//
// Begin Local Includes
//
#include <QString>
#include <omuTempVariable.h>
#include <skcSketch.h>
#include <sesCSketchCmd.h>
#include <typTypeTag.h>
#include <cowListInt.h>
#include <omiBlkBitVect.h>
//
// Forward Declarations
//
class gslPoint;
class gslVector;
class gslMatrix;
class skcSketch;
class omuArguments;
class omuPrimTuple;
class brpHitRecord;
class skcDisplayOptions;
class omiBlkBitVect;

//
// Command names strings, these can change to accomodate new styles
// without changing the functional mapping
//
#define SkcCmd_CreateSketch            "ConstrainedSketch"
#define SkcCmd_SketchRepository        "sketches"

#define SkcCmd_Line                     "Line"
#define SkcCmd_Circle                   "CircleByCenterPerimeter"
#define SkcCmd_Ellipse                  "EllipseByCenterPerimeter"
#define SkcCmd_Rectangle                "rectangle"
#define SkcCmd_ArcSE                    "ArcByStartEndTangent"
#define SkcCmd_ArcCSE                   "ArcByCenterEnds"
#define SkcCmd_Arc3Points               "Arc3Points"
#define SkcCmd_Spline                   "Spline"
#define SkcCmd_Spot                     "Spot"

#define SkcCmd_ConstructionLine         "ConstructionLine"
#define SkcCmd_ConstructionCircle       "ConstructionCircleByCenterPerimeter"
#define SkcCmd_AssignCenterline         "assignCenterline"
#define SkcCmd_AssignCenterOfTwist      "assignCenterOfTwist"

///variables
#define SkcCmd_Parameter                "Parameter"

///dimensions
#define SkcCmd_DimHor                   "HorizontalDimension"
#define SkcCmd_DimVer                   "VerticalDimension"
#define SkcCmd_DimObl                   "ObliqueDimension"
#define SkcCmd_DimRad                   "RadialDimension"
#define SkcCmd_DimAng                   "AngularDimension"
#define SkcCmd_DimDist                  "DistanceDimension"
#define SkcCmd_DimAutomatic             "autoDimension"
#define SkcCmd_ConAndDimAutomatic       "autoConstrainAndDimension"

/// constraints
#define SkcCmd_ConAutomatic             "autoConstrain"  
#define SkcCmd_ConCoincident            "CoincidentConstraint"
#define SkcCmd_ConConcentric            "ConcentricConstraint"
#define SkcCmd_ConTangent               "TangentConstraint"
#define SkcCmd_ConParallel              "ParallelConstraint"
#define SkcCmd_ConPerpendicular         "PerpendicularConstraint"
#define SkcCmd_ConFixed                 "FixedConstraint"
#define SkcCmd_ConEqualLength           "EqualLengthConstraint"
#define SkcCmd_ConEqualRadius           "EqualRadiusConstraint"
#define SkcCmd_ConHorizontal            "HorizontalConstraint"
#define SkcCmd_ConVertical              "VerticalConstraint"
#define SkcCmd_ConSymmetry              "SymmetryConstraint"
#define SkcCmd_ConMidpoint              "EqualDistanceConstraint"
#define SkcCmd_Evaluate                 "evaluate"

#define SkcCmd_Undo                     "undo"
#define SkcCmd_Redo                     "redo"

#define SkcCmd_SetPrimaryObject         "setPrimaryObject"
#define SkcCmd_UnSetPrimaryObject       "unsetPrimaryObject"

#define SkcCmd_TrimCurve                "autoTrimCurve"
#define SkcCmd_ExtendCurve              "trimExtendCurve"
#define SkcCmd_BreakCurve               "breakCurve"
#define SkcCmd_Fillet                   "FilletByRadius"
#define SkcCmd_SetFilletRadius          "setFilletRadius"
#define SkcCmd_Delete                   "delete"
#define SkcCmd_DeleteParameter          "deleteParameter"
#define SkcCmd_CopyObjects              "copyObjects"  /* obsolete A5 */

#define SkcCmd_CopyMove                 "copyMove"
#define SkcCmd_CopyRotate               "copyRotate"
#define SkcCmd_CopyMirror               "copyMirror"
#define SkcCmd_CopyScale                "copyScale"
#define SkcCmd_Move                     "move"
#define SkcCmd_Rotate                   "rotate"
#define SkcCmd_Mirror                   "mirror"
#define SkcCmd_Scale                    "scale"

#define SkcCmd_Drag                     "dragEntity"
#define SkcCmd_MergeVertices            "mergeVertices"
#define SkcCmd_RemoveGapsAndOverlaps    "removeGapsAndOverlaps"
#define SkcCmd_RepairShortEdges         "repairShortEdges"


#define SkcCmd_ChangeDimension          "changeDimension"
#define SkcCmd_SetAsConstruction        "setAsConstruction"
#define SkcCmd_UnsetConstruction        "unsetConstruction"

#define SkcCmd_PasteSketch              "retrieveSketch"
#define SkcCmd_SketchSaveAs             "SketchSaveAs"

#define SkcCmd_StandAlone               "STANDALONE"
#define SkcCmd_SuperImpose              "SUPERIMPOSE"
#define SkcCmd_ViewAxisym               "AXISYM"
#define SkcCmd_ViewNormal               "REGULAR"
#define SkcCmd_On                       "ON"
#define SkcCmd_Off                      "OFF"

// Repository names
#define SkcCmd_ParameterFromRepository     "parameters"
#define SkcCmd_GeometryRepository          "geometry"
#define SkcCmd_ReferenceGeometryRepository "referenceGeometry"
#define SkcCmd_DimensionRepository         "dimensions"
#define SkcCmd_ConstraintRepository        "constraints"
#define SkcCmd_VertexRepository            "vertices"
#define SkcCmd_ReferenceVertexRepository   "referenceVertices"


// sketch command argument names
#define SkcCmd_Name                      "name"



//
// Class definition
//

class skcKSketchCmd
{
public:
    // Constructors, Destructor

    skcKSketchCmd()
        : sketchVarName()
    {

    };

    //
    //  constructor .
    //     - construct a named sketch from scratch
    //     - construct a named sketch from the repository of sketches
    // This constructors will issue python commands to create sketch
    //

    // constructs a new clean-sheet sketch with given name
    // -1 => sketch will calculate a suitable default grid size
    skcKSketchCmd(
        const QString& name,
        double sheetSize,
        double gridSize = -1.0
    );

    // less-preferred version (no recipe)
    skcKSketchCmd(
        const QString& name,
        double sheetSize,
        double gridSize,
        gslMatrix& sktrans
    );

    // more-preferred version (use a transform recipe)
    skcKSketchCmd(const char* name,
        double sheetSize,
        double gridSize,
        const char* sktrans_name);

    // feature sketch constructor
    skcKSketchCmd(
        const omuTempVariable& sktName,
        skcSketch* sk
    );

    // constructs a copy of the named sketch using the command copy-ctor
    skcKSketchCmd(
        const QString& source, 
        const QString& target
    );

    //
    // Interface to manipulate the sketch
    //
    // These methods will issue python commands to modify the sketch
    // instances of this object represent.
    //

// Profile geometry commands

    void Line(const gslPoint&, const gslPoint&);
    void Circle(const gslPoint&, const gslPoint&);
    void Ellipse(const gslPoint&, const gslPoint&, const gslPoint&);
    void Rectangle(const gslPoint&, const gslPoint&, const double);
    void ArcSE(const gslPoint&, const gslPoint&, int geomId);
    void ArcCSE(const gslPoint&, const gslPoint&, const gslPoint&,
        bool isArcACW);
    void Arc3Points(const gslPoint&, const gslPoint&, const gslPoint&);
    void Spline(int, const gslPoint[]);

    // Construction geometry commands

    void ConstructionLine(const gslPoint&,       // start pt
        const gslPoint&);      // end pt
    void ConstructionLineAng(const gslPoint&,    // thru point
        double);             // angle degrees
    void ConstructionCircle(const gslPoint&,     // center pt
        const gslPoint&);    // circum pt

    void Spot(const gslPoint&);

    // Dimension creating commands
    void AutomaticConstrainAndDimension(const cowListInt& geomIds);
    void AutomaticDimension(const cowListInt& geomIds);
    void DimHor(int,                  // 1st vertex id
        int,                  // second vertex id
        const gslPoint&,
        double value);      // text posn    
    void DimVer(int,                  // 1st vertex id
        int,                  // second vertex id
        const gslPoint&,
        double value);      // text posn
    void DimObl(int,                  // 1st vertex id
        int,                  // second vertex id
        const gslPoint&,
        double value);      // text posn
    void DimRad(int,                  // arc/circle geom id
        const gslPoint&,
        double value);      // text posn
    void DimEllipseMajorRad(int,                  // arc/circle geom id
        const gslPoint&,
        double value);      // text posn
    void DimEllipseMinorRad(int,                  // arc/circle geom id
        const gslPoint&,
        double value);      // text posn

    void DimAng(int,                  // line1 geom id
        int,                  // line2 geom id
        const gslPoint&,
        double value);      // text posn

    void DimDist(int,
        int,
        bool ifgeom1,
        bool ifgeom2,
        const gslPoint&,// text posn
        double value);


    // Constraints
    void AutomaticConstraint(const cowListInt& geomIds);
    void HorizontalConstraint(int geomId, bool addUndoState = true);
    void VerticalConstraint(int geomId, bool addUndoState = true);
    void TangentConstraint(int geomId1, int geomId2, bool addUndoState = true);
    void PerpendicularConstraint(int geomId1, int geomId2, bool addUndoState = true);
    void ParallelConstraint(int geomId1, int geomId2, bool addUndoState = true);
    void CoincidentConstraint(int entId1, int entId2, bool ifgeom1, bool ifgeom2, bool addUndoState = true);
    void ConcentricConstraint(int entId1, int entId2, bool ifgeom1, bool ifgeom2, bool addUndoState = true);
    void FixedConstraint(int entId, bool ifgeom);
    void EqualLengthConstraint(int geomId1, int geomId2);
    void EqualRadiusConstraint(int geomId1, int geomId2);
    void SymmetryConstraint(int entId1, int entId2, int midgeomId, bool bifgeom);
    void MidpointConstraint(int entId1, int entId2, int midgeomId, bool ifgeom, bool addUndoState = true);
    // Housework

    void SetPrimaryObject(bool orgasmatron = true);
    void UnSetPrimaryObject();
    void ResetView();
    void Undo();
    void Redo();
    void SetOptions(
        const QString& sketchName,
        double sheetSize,
        double gridSize,
        bool sheetAuto,
        bool gridAuto,
        int dimPrecision,
        skcViewEnm view_type = skc_NORMAL_VIEW);

    void ShiftGridOrigin(const gslPoint& origin);
    void ShiftGridAngle(double angle);

    void ModifyImageScale(double xscale, double yscale);
    void ModifyImageOrigin(double x, double y);

    void SetConstructionDisplay(bool onoff);
    void SetDisplayDimensions(bool onoff);

    // Edit

    void TrimCurve(int,                   // geom
        const gslPoint&);       // near pt

    void ExtendCurve(int,                 // first geom
        int,                 // second geom
        const gslPoint&,      // first near pt
        const gslPoint&);     // second near pt

    void BreakCurve(int,                  // first geom
        int,                  // second geom
        const gslPoint&,       // first near pt
        const gslPoint&);      // second near pt

    void Fillet(int,                      // first geom
        int,                      // second geom
        const gslPoint&,           // first near pt
        const gslPoint&,           // second near pt
        double);                    // blend radius

    void SetFilletRadius(int,             // geom
        double);           // blend radius
    void Delete(const cowListInt& geomIds,
        const cowListInt& vertexIds,
        const cowListInt& dimIds,
        const cowListInt& constraintIds);

    void OffsetCurves(const omiBlkBitVect& ids,
        bool onYourLeft,
        double offset_distance,
        bool retainShape);

    void Translate(
        const gslVector&,                  // move the list by vector
        const cowListInt geomIds,  // list of geom ids
        const cowListInt spotIds,          //..list of spots
        bool  makeCopy
    );

    void Rotate(
        const gslPoint&,                   // center of rotation
        double,                             // angle in degrees (+ve is CCW)
        const cowListInt geomIds,          // list of geom ids
        const cowListInt spotIds,          //..list of spots
        bool makeCopy);

    void Mirror(
        int,                              //mirror line id
        const cowListInt geomIds,  // list of geom ids
        const cowListInt spotIds,          //..list of spots
        bool makeCopy);

    void Scale(
        double,                             // scale value
        const gslPoint&,                   // center point for scaling
        const cowListInt geomIds,  // list of geom ids
        const cowListInt spotIds,          //..list of spots
        bool makeCopy);

    void Drag(
        const gslArrayPoint& points,       // intermediate points
        int entityId,                      // entity to be moved
        typTypeTag entityType);

    void MergeVertices(
        double,                             // value for merging
        int,                              // nmr vertices
        const int*);                      // vertex ids

    void RepairShortEdges(
        double,                             // tol value 
        int,                              // nmr geoms
        const int*);                      // geom ids

    void RemoveGapsAndOverlaps(
        double,                             // tol value 
        int,                              // nmr geoms
        const int*);                      // geom ids

    void ModifyDimTextPoint(int dimId, const gslPoint& newPnt);

    void AssignCenterline(int);           // geom

    void AssignCenterOfTwist(int);          //geom id

    void setAsConstruction(const cowListInt& geomIds);
    void unsetConstruction(const cowListInt& geomIds);

    // Retrieve & SaveAs

    void PasteSketch(
        const QString& sketch_name);        // sketch variable name

    void SketchSaveAs(
        const QString& save_name);          // string

    void ProjectEdges(
        int                 nmr_edges,
        const brpHitRecord** edges,
        bool associate,
        uint                upToFeatureName = 0);

    void ProjectReferences(
        int                 nmr_edges,
        const brpHitRecord** edges,
        uint                upToFeatureName = 0);

    const skcSketch* GetSketch() const;
    const omuTempVariable& GetVarName() { return sketchVarName; };
    const omuTempVariable& GetDimDictVarName() { return dimDictVar; };
    const omuTempVariable& GetGeomDictVarName() { return geomDictVar; };
    const omuTempVariable& GetVertexDictVarName() { return vertexDictVar; };
    const omuTempVariable& GetConDictVarName() { return conDictVar; };
    QString GetSketchName() { return sketchName; }
    QString GetOriginalSketchName() { return originalSketchName; }

    // Interface to manage Tempory variable names.
    void CreateTempVars();
    void CreateTempReferenceVars();

    // command to indicate those vertices to be used as placement
    // constraints
    void ConstraintReferences(int v1,        // 1st vertex id
        int v2 = 0);   // second vertex id

    // pattern
    void LinearPattern(const omiBlkBitVect& geomids,
        int nmrI_dir1,
        double spc_dir1,
        double angle_dir1,
        bool flip_dir1,
        int nmrI_dir2,
        double spc_dir2,
        double angle_dir2,
        bool flip_dir2,
        const omiBlkBitVect& vertids = omiBlkBitVect());

    void RadialPattern(const omiBlkBitVect& ids,
        int nmr_inst,
        double tot_ang,
        const gslPoint& center,
        const omiBlkBitVect& vertids = omiBlkBitVect());

    /// converts an ske_Sketch to skcSketch, returns true if sketch was ske
    bool ConvertSketchIfNeeded(const QString& sketchName);

protected:
    omuTempVariable sketchVarName;  // 0 Variable name of the sketch

    omuTempVariable geomDictVar;      // 16 Variable name of the geom dictionary.
    omuTempVariable vertexDictVar;    // 32 Variable name of the vertex dict..
    omuTempVariable dimDictVar;       // 48 Variable name of the dimension dict.
    omuTempVariable conDictVar;       // 64 Variable name of the constraint dict.    
    omuTempVariable refGeomDictVar;   // 80 Variable name of the ref geom
    omuTempVariable refVertexDictVar; // 96 Variable name of the ref vertex

    QString sketchName;              // 112, 14; 120, 15 name of sketch
    QString originalSketchName;      // 128, 16; 136, 17 when making a copy, cache original name

private:

    // Utility functions for creating argument lists
    void Put(omuArguments&, const QString&, const gslPoint&);
    void Put(omuArguments&, const QString&, const gslVector&);
    void PutGeom(omuArguments&, const QString&, int geomID);
    void PutDim(omuArguments&, const QString&, int dimID);
    void PutVertex(omuArguments&, const QString&, int vertexID);

    void Put(omuPrimTuple&, const gslPoint&);
    void Put(omuPrimTuple&, const gslVector&);
    void PutGeom(omuPrimTuple&, int geomID);
    void PutDim(omuPrimTuple&, int dimID);
    void PutConstraint(omuPrimTuple&, int conID);
    void PutVertex(omuPrimTuple&, int vertexID);

    // Utils to avoid random noise when number is near 0.0, e.g. 1.23456789e-21
    double ResAbs(double) const;
    double ResNor(double) const;

    void GetUniquePoint(const skcGeom* geometry, gslPoint& point)const;

    const skcSketch* sketch; // 144, 18

};

#endif  // #ifdef skcKSketchCmd_h