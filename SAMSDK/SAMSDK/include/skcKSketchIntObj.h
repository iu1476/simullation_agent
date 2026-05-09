/* -*- mode: c++ -*- */
#ifndef skcKSketchIntObj_h
#define skcKSketchIntObj_h

//
// Begin Local Includes
//
#include <omuInterfaceObj.h>
#include <skcConstraint.h>
#include <ftrPrimaryObjShortcut.h>
//
// Forward declarations 
//
class skcSketch;
class omuPrimTuple;
class gmlFile;
class gmlSketchWrapper;
class basMdb;
class gslPoint;
class gslVector;
class skcEntity;
class skcGeom;
class omiBlkBitVect;
//
// Class definition
//

class skcKSketchIntObj : public omuInterfaceObj
{
public:
    // Constructors, Destructor

    skcKSketchIntObj(const omuShortcut&, const skcSketch*);
    skcKSketchIntObj(const omuShortcut&, const QString& modelName, uint partid);
    skcKSketchIntObj(const omuShortcut&, ftrPrimaryObjShortcut owner,
        int feat_id, int sketchNumber);
    skcKSketchIntObj(const skcKSketchIntObj& copy);
    ~skcKSketchIntObj();

    static const char* TypeName();    // used for dynamic typing.

    //////////////////////////////////////////////////////////////
    // Regular geometry Constructors
    omuPrimitive* Line(omuArguments&);
    omuPrimitive* ArcCSE(omuArguments&);
    omuPrimitive* Arc3Points(omuArguments&);
    omuPrimitive* Circle(omuArguments&);
    omuPrimitive* Ellipse(omuArguments&);
    omuPrimitive* Rectangle(omuArguments&);
    omuPrimitive* ArcSE(omuArguments&);
    omuPrimitive* Spline(omuArguments&);

    //////////////////////////////////////////////////////////////
    // Construction geometry Constructors
    omuPrimitive* ConstructionLine(omuArguments&);
    omuPrimitive* ConstructionCircle(omuArguments&);
    omuPrimitive* Spot(omuArguments&);

    //////////////////////////////////////////////////////////////
    // Housework
    omuPrimitive* Undo(omuArguments&);
    omuPrimitive* Redo(omuArguments&);
    /*     omuPrimitive *SetOptions (omuArguments &); */

        ///variables
    omuPrimitive* Parameter(omuArguments&);
    //////////////////////////////////////////////////////////////
    // Dimension Constructors
    omuPrimitive* ConAndDimAutomatic(omuArguments&);
    omuPrimitive* DimAutomatic(omuArguments&);
    omuPrimitive* DimHor(omuArguments&);
    omuPrimitive* DimVer(omuArguments&);
    omuPrimitive* DimObl(omuArguments&);
    omuPrimitive* DimRad(omuArguments&);
    omuPrimitive* DimAng(omuArguments&);
    omuPrimitive* DimDist(omuArguments&);

    omuPrimitive* Paste(omuArguments&);
    //////////////////////////////////////////////////////////////
    int CreateConstraint(omuArguments& args, skcConstraintType consType);

    // Constraint Constructors
    omuPrimitive* ConAutomatic(omuArguments&);
    omuPrimitive* ConCoincident(omuArguments&);
    omuPrimitive* ConConcentric(omuArguments&);
    omuPrimitive* ConTangent(omuArguments&);
    omuPrimitive* ConParallel(omuArguments&);
    omuPrimitive* ConPerpendicular(omuArguments&);
    omuPrimitive* ConFixed(omuArguments&);
    omuPrimitive* ConEqualLength(omuArguments&);
    omuPrimitive* ConHorizontal(omuArguments&);
    omuPrimitive* ConVertical(omuArguments&);
    omuPrimitive* ConSymmetry(omuArguments&);
    omuPrimitive* ConMidpoint(omuArguments&);
    omuPrimitive* ConEqualRadius(omuArguments&);
    omuPrimitive* Evaluate(omuArguments&);
    omuPrimitive* Delete(omuArguments&);
    omuPrimitive* DeleteParameter(omuArguments&);
    omuPrimitive* Fillet(omuArguments&);

    omuPrimitive* CopyMove(omuArguments&);
    omuPrimitive* CopyRotate(omuArguments&);
    omuPrimitive* CopyMirror(omuArguments&);
    omuPrimitive* CopyScale(omuArguments&);
    omuPrimitive* Move(omuArguments&);
    omuPrimitive* Rotate(omuArguments&);
    omuPrimitive* Mirror(omuArguments&);
    omuPrimitive* Scale(omuArguments&);


    //////////////////////////////////////////////////////////////
    // Edit

    omuPrimitive* TrimCurve(omuArguments&);
    omuPrimitive* ExtendCurve(omuArguments&);
    omuPrimitive* BreakCurve(omuArguments&);
    omuPrimitive* MergeVertices(omuArguments&);
    omuPrimitive* RemoveGapsAndOverlaps(omuArguments& args);
    omuPrimitive* RepairShortEdges(omuArguments& args);
    /*     omuPrimitive *SetFilletRadius (omuArguments &); */
    omuPrimitive* Drag(omuArguments&);
    omuPrimitive* AssignCenterline(omuArguments&);
    omuPrimitive* AssignCenterOfTwist(omuArguments&);
    omuPrimitive* LinearPattern(omuArguments&);
    omuPrimitive* RadialPattern(omuArguments&);
    omuPrimitive* OffsetCurves(omuArguments&);
    omuPrimitive* SetConstructionGeom(omuArguments&);
    omuPrimitive* UnsetConstructionGeom(omuArguments&);

    //////////////////////////////////////////////////////////////
    // Debug
    omuPrimitive* Print(omuArguments&);

    /////////////////////////////////////////////////////////////
    // Export
    omuPrimitive* WriteAcisFile(omuArguments& args);
    omuPrimitive* WriteIgesFile(omuArguments& args);
    omuPrimitive* WriteVdaFile(omuArguments& args);
    omuPrimitive* WriteStepFile(omuArguments& args);

    /////////////////////////////////////////////////////////////
    // Query
    omuPrimitive* ConvertFromWorld(omuArguments& args);
    omuPrimitive* GetDistance(omuArguments& args);
    omuPrimitive* GetAngle(omuArguments& args);
    omuPrimitive* CompareTangentAtProfileStart(omuArguments& args);
    /////////////////////////////////////////////////////////////
    // View Manip
    omuPrimitive* outputToXMT(omuArguments&);
    omuPrimitive* ResetView(omuArguments&);
    omuPrimitive* SetPrimaryObject(omuArguments&);
    omuPrimitive* UnSetPrimaryObject(omuArguments&);

    //////////////////////////////////////////////////////////////
    // Obsolete during V1
    /*   omuPrimitive *SetOptionsObsolete (omuArguments &); */

    // Get methods for member access.
    omuPrimitive* GetName();
    omuPrimitive* GetParameter();
    omuPrimitive* GetGeometry();           // Get the geometry list object.
    omuPrimitive* GetDimension();          // Get the dimension list object.
    omuPrimitive* GetConstraint();          // Get the constraint list object    
    omuPrimitive* GetVertexDict();         // Get the vertex list object.

    omuPrimitive* GetSketchOptions();      // sketch options object
    omuPrimitive* NumGeoms(void);          // Nmr visible geoms
    omuPrimitive* NumVertices(void);       // Nmr visible vertices

    omuPrimitive* GetImageOptions();      // sketch image options object

    virtual  omuPrimitive* Copy() const;

    skcSketch& GetSketch(basMdb&) const;
    const skcSketch& ConstGetSketch() const;

    QString SketchPath() const;
    QString SketchName() const;

protected:

private:

    void AddVertexSymmetryConstraint(skcGeom* ent1, skcGeom* ent2, skcGeom* ent3, skcSketch* sketch, int parentConId);
    void RangeCheck(const QString& argName,
        double value, double min, double max);
    void RangeCheck(const QString& argName,
        int value, int min, int max);

    QString   modelName; // 584, 73; 592, 74
    uint       sketchId; // 600, 150

    bool sketchFromFeature; // 604
    ftrPrimaryObjShortcut owner; // 608, 76
    int _featId;  // 632, 158 ID of the feature to which the sketch belongs
    int _sketchNumber; // 636, 159 0 is profile, 1 is path,...
    //
    // Helper functions to get verts, geoms, and dims from the command
    // arguments.
    //
    void GetVertex(omuPrimTuple& args, int& id);
    void GetGeom(omuPrimTuple& args, int& id);
    void GetDim(omuPrimTuple& args, int& id);

    void GetCon(omuPrimTuple& args, int& id);
    int GetGeomList(omuArguments& args, omiBlkBitVect& geomIds);
    /* int GetGeomAndDimList(omuArguments &args,int *&id); */
    int GetVertexList(omuArguments& args, int*& id);
    int GetVertexList(omuArguments& args, const QString& keyword, omiBlkBitVect& vertIds);
    void GetVertex(omuArguments& args, const QString&, int& id);
    void GetGeom(omuArguments& args, const QString&, int& id);
    skcEntity* GetEntity(omuArguments& args, const QString&, skcSketch& sketch);
    void GetDim(omuArguments& args, const QString&, int& id);
    void WriteSketchFile(skcSketch& sketch, gmlFile& exportFile);
    int GetGeomList(omuArguments& args, const QString&,
        omiBlkBitVect& geomIds);
    void GetGeomDimAndConList(omuArguments& args, const QString&,
        omiBlkBitVect& geomIds,
        omiBlkBitVect& vertIds, // only if spot
        omiBlkBitVect& dimIds,
        omiBlkBitVect& conIds);
    void GetGeomAndVertList(omuArguments& args, const QString&,
        omiBlkBitVect& geomIds,
        omiBlkBitVect& vertIds // only if spot
    );

    int GetVertexList(omuArguments& args, const QString&, int*& id);

    virtual QString CommandPath(const QString& path,
        const QString& methodName,
        omuArguments& args) const;

};

#endif  // #ifdef skcKSketchIntObj_h