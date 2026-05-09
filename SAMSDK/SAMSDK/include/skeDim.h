/* -*- mode: c++ -*- */
#ifndef skeDim_h
#define skeDim_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//

// Begin local includes
#include <gdrTypes.h>
#include <gslPoint.h>
#include <gslVector.h>
#include <skeGeom.h>
#include <typTypeTag.h>
#include <omuPrimEnum.h>
#include <clsUid.h>
#include <QString>

class aioostream;
class skeSketch;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;


//
// Constants
//

// Dimension draw types
enum DimDrawType { NORMAL_DIM, DOOMED_DIM };

// dim shape types
enum DimShapeType {
    HOR_ABOVE, HOR_BELOW, HOR_BETWEEN,
    VER_RIGHT, VER_LEFT, VER_BETWEEN
};

#define MAX_DIM_CHARS 40

//
// Base class definition
//

class skeDim
{
public:
    friend class skeSketch;    // so only Sketch can assign id

// Constructors, Destructor

    skeDim(const skeGeom*,
        const skeGeom*,
        const skeSkVertex*,
        const skeSkVertex*);
    skeDim(const skeDim&);
    virtual ~skeDim();

    // Operators 

    skeDim& operator=(const skeDim&);
    bool operator==(const skeDim&) const;
    bool operator!=(const skeDim&) const;

    // Member functions

    uint GetID() const;

    void UpdateReferences(const skeGeom*,
        const skeGeom*,
        const skeSkVertex*,
        const skeSkVertex*);

    virtual bool OK() const = 0;                 // is dimn's sanity OK?

    virtual QString Text(int) const = 0;        // nmr decimal places
    virtual const gslPoint& TextPoint() const = 0;
    virtual double TextAngle() const = 0;
    virtual double GetValue() const = 0;

    int GetColor() const;                      // color index
    void SetColor(const int);
    void ResetColor();

    // return tangency direction at point
    virtual bool TangencyAtPoint(             // success/failed
        const gslPoint&,                            // point
        gslVector&) const = 0;                      // tangent direction

        // optional reference info
    const skeGeom* ReferenceGeomA() const;         // first ref. geom
    const skeGeom* ReferenceGeomB() const;         // second ref. geom
    const skeSkVertex* ReferenceVertexA() const;   // first ref. vertex
    const skeSkVertex* ReferenceVertexB() const;   // second ref. vertex

    void SetDrawType(DimDrawType);               // draw type
    DimDrawType GetDrawType() const;
    virtual void TextAndArrow(double grid,
        gslPoint& start,
        gslPoint& end,
        gslPoint& text,
        gdrPositionEnum& pos) const = 0;
    virtual bool LeaderLines(double grid, gslPoint& start1,
        gslPoint& end1,
        gslPoint& start2,
        gslPoint& end2) const = 0;
    gdrPositionEnum ComputeLocation(
        const gslPoint&,
        const gslPoint&) const;


    virtual void Regenerate() = 0;               // fix up dimension

    virtual void Print(aioostream&) const = 0;     // print info details

    // messaging/database interface
    virtual typTypeTag DynTypeId() const;

    static typTypeTag TypeId();


    // Variables.  MUST be declared const since they're public

private:
    uint            _id;
    int             _color;
    DimDrawType       _draw_type;                      // normal or deleted
    const skeGeom* _reference_geomA;
    const skeGeom* _reference_geomB;
    const skeSkVertex* _reference_vertexA;
    const skeSkVertex* _reference_vertexB;


public:

    // Messaging/Database interface
    skeDim(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

typedef omuPrimEnum<DimDrawType, 1> skeDimDrawTypeConst;
typedef omuPrimEnum<DimShapeType, 1> skeDimShapeTypeConst;


#endif  // #ifdef skeDim_h


