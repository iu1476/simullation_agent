/* -*- mode: c++ -*- */
#ifndef skcSketchDO_h
#define skcSketchDO_h

//
// Includes
//

// Begin local includes
#include <g3dPoint.h>
#include <g3dPlane.h>
#include <g3dXForm.h>

#include <gslPoint.h>
#include <gslVector.h>
#include <gslBBox.h>
#include <cowListInt.h>
#include <skcTypes.h>
#include <omiIntTable.h>
#include <cowMapInt2ListInt.h>
//
// Forward declarations
//


class skcSketch;
class gdrASelector;
class gdrRenderer;
class skcGeom;
class skcVertex;
class skcDim;
class skcConstructionLine;
class gslBBox;
class skcTrimExtend;

//
// Class definitions
//
///////////////////////////
// Private helpers
enum skcVertexTypes
{
    skc_Foreground = 0x1,
    skc_Background = 0x2
};

struct skcDisplayGeom
{
    const skcGeom* _geom;               // 0, ptr to geom
    g3dPoint* _start_pt;              // 8, 1 start of polyline
    int       _num_pnts;               // 16, 4 number of points
    int       _geom_id;                // 20, 5 corresponding geom id
    int       _color;                  // 24, 6 geom color
    int       _type;                   // 28, 7 type id
    bool        _highlight; // 32
    skcIPFlavor _ipFlavor; // 36, 9
};

struct skcDisplayDim
{
    g3dPoint* _start_pt; // 0, 0 start of polyline
    int _num_pnts; // 8, 2 number of points
   // const char *_string;                 // text
    g3dPoint _point; // 12, 3 text point
   // double      _angle;                  // text angle
    int _dim_id; // 28, 7 corresponding dim id
    int _color; // 32, 8 dim color
    bool _highlight; // 36
};

struct skcDisplayConstraint
{
    int       _con_id;                 // corresponding constraint id
    int       _color;                  // constraint color
    bool        _highlight;
};

struct skcDisplayVertex
{
    g3dPoint   _vertex;                  // 0, point
    int       _vertex_id;               // 16, 4 point id
    skcVertexTypes _type;                    // 20, type id
    bool        _highlight; // 24
};

struct skcDisplayPoint
{
    g3dPoint   _point;                  // interesting point coords
    gslPoint   _pointGsl;               // double version
    int       _point_id;               // IP id
    int       _owner_geom_id;          // owner geom id
    int       _type;                   // type code
    g3dPoint   _projline;               // optional projection line pt
    bool        _highlight;
    skcIPFlavor ipFlavor;
};

typedef skcDisplayGeom* skcDisplayGeomPtr;
typedef skcDisplayDim* skcDisplayDimPtr;
typedef skcDisplayConstraint* skcDisplayConstraintPtr;
typedef skcDisplayVertex* skcDisplayVertexPtr;
typedef skcDisplayPoint* skcDisplayPointPtr;

// macros for omiIntTable of displaygeoms
OMIBLOCKEDARRAY_DECL(skcDisplayGeomPtr, skcBlockedArrayDisplayGeom);
OMITABLEBLOCK_DECL(skcDisplayGeomPtr, skcUintTableBlockDisplayGeom);
OMIINTTABLE_DECL(skcDisplayGeomPtr, skcDisplayGeomTable);

// macros for omiIntTable of displayverts
OMIBLOCKEDARRAY_DECL(skcDisplayVertex*, skcBlockedArrayDisplayVertex);
OMITABLEBLOCK_DECL(skcDisplayVertex*, skcUintTableBlockDisplayVertex);
OMIINTTABLE_DECL(skcDisplayVertex*, skcDisplayVertexTable);

// macros for omiIntTable of displayDim
OMIBLOCKEDARRAY_DECL(skcDisplayDim*, skcBlockedArrayDisplayDim);
OMITABLEBLOCK_DECL(skcDisplayDim*, skcUintTableBlockDisplayDim);
OMIINTTABLE_DECL(skcDisplayDim*, skcDisplayDimTable);

// macros for omiIntTable of displayConstraints
OMIBLOCKEDARRAY_DECL(skcDisplayConstraint*, skcBlockedArrayDisplayConstraint);
OMITABLEBLOCK_DECL(skcDisplayConstraint*, skcUintTableBlockDisplayConstraint);
OMIINTTABLE_DECL(skcDisplayConstraint*, skcDisplayConstraintTable);

// macros for omiIntTable of displayPoints
OMIBLOCKEDARRAY_DECL(skcDisplayPoint*, skcBlockedArrayDisplayPoint);
OMITABLEBLOCK_DECL(skcDisplayPoint*, skcUintTableBlockDisplayPoint);
OMIINTTABLE_DECL(skcDisplayPoint*, skcDisplayPointTable);

class skcSketchDO
{

public:

    skcSketchDO(const skcSketch& sketch);
    ~skcSketchDO();

    gslBBox GetBBox() const { return _bbox; }

    void Clear();
    void Load(const skcSketch&);

    ///////////////////////////
    // Internal discretization routines (Generate)
    void Init();
    void GenerateGeoms(const skcSketch&, gslBBox& geomBbox);
    void GenerateVerts(const skcSketch&, gslBBox& spotBbox);
    //    void GeneratePoints(const skcSketch&);
    void GenerateDims(const skcSketch&, gslBBox& dimBBox);
    void GenerateConstraints(const skcSketch&);

    void AddTempConstructionLine(const skcConstructionLine& cLine,
        int id,
        skcIPFlavor ipFlavor,
        const skcSketch* sketch);

    void ClearGeoms();
    void ClearVertices();
    void ClearDims();
    void ClearConstraints();
    void ClearPoints();

    // temporarily adds horizontal, vertical, parallel and perpendicular
    // lines to the sketchdo's list of geoms
    void AddInterestingLinesToDisplay(const skcSketch*,
        const gslPoint& pnt, int geomId);
    void RefreshInterestingLines(const skcSketch*); // add interesting lines again

    void SetCountConstraints(bool tf) { _countConstraints = tf; }
    void AddConstraintOnGeom(int geomId, int conId);
    void AddConstraintOffGeom(int geomId, int conId);

    skcDisplayGeomTable          _geom_polylines; // 0, 0 discretized edge array
    skcDisplayVertexTable        _verts; // 24, vert array
    skcDisplayPointTable         _points; // 48, point array
    skcDisplayDimTable           _dims; // 72
    skcDisplayConstraintTable    _constraints; // 96

    gslBBox                      _bbox; // 120

    skcTrimExtend* _trimmer; // 216, 27

    bool _countConstraints; // 224, 224
    cowMapInt2ListInt _numConstraintsOnGeom; // 232
    cowMapInt2ListInt _numConstraintsOffGeom; // 256

    ///////////////////////
    // Hidden
    skcSketchDO(const skcSketchDO&);
    skcSketchDO& operator=(const skcSketchDO&);
    int operator==(const skcSketchDO&) const;
    int operator!=(const skcSketchDO&) const;

private:
    void AddTempConstructionLines(const skcSketch*);

    // following 3 members are for adding temp construction lines
    // so that preselection in skcK_SketchLineProcedure will 
    // show construction hints (H, V, tangent, perp)
    gslPoint _pntForInterestingLines; // 280, 35 cached point for temp construction
    int _geomIDForInterestingLines; // 320, 80 cached geomid for temp construction
    bool _areInterestingLinesDisplayed; // 324
};

#endif  // #ifdef skcSketchDO_h