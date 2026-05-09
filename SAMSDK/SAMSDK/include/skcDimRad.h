/* -*- mode: c++ -*- */
#ifndef skcDimRad_h
#define skcDimRad_h

//
// Includes
//
// Begin local includes

#include <skcDim.h>
#include <gslPoint.h>
#include <gslVector.h>
#include <typTypeTag.h>

#include <omuPrimEnum.h>
//End local includes

class pntPrettyPrint;
class skcGeom;
class skcSketch;
class skcVertex;
class skcCircle;
class skcConstructionCircle;
class clsWriteVisitor;
class clsReadVisitor;
class clsClassRegistrar;

//
// Class definition
//
enum skcDimRadDimType
{
    skc_DimRad_RADIUS = 0,
    skc_DimRad_DIAMETER,
    skc_DimRad_MAJOR_RADIUS,
    skc_DimRad_MINOR_RADIUS
};
typedef omuPrimEnum<skcDimRadDimType, 1> skcDimRadDimTypeConst;



class skcDimRad : public skcDim
{
public:
    enum curveType
    {
        skc_ARC = 0,
        skc_CIRCLE,
        skc_CONSTRUCTIONCIRCLE,
        skc_ELLIPSE
    };

    friend class skcSketch;    // so only Sketch can assign id

    skcDimRad(const skcGeom*, const gslPoint&, skcDimRadDimType type, bool isReference = false);
    skcDimRad(const skcDimRad&);
    ~skcDimRad();

    // Operators 

    skcDimRad& operator=(const skcDimRad&);
    bool operator==(const skcDimRad&) const;
    bool operator!=(const skcDimRad&) const;

    // Member functions
    curveType CurveType()const { return _curve_type; }
    virtual int GetNmrEntities()const;
    virtual const skcEntity* ConstGetEntity(int i)const;
    skcDimRadDimType GetDimType()const { return _dimtype; };
    virtual skcDim* Copy()const;
    virtual void RecoverPointersFromIds(skcSketch& sketch);

    /// Update geom/vertex ids given a map of old ids to new ids
    void UpdateEntityIds(const omiIntTableInt& geomMap, const omiIntTableInt& vertexMap);

    virtual bool RecreateDcmData(skcSketch& sketch);

    void TextAndArrow(double grid, gslPoint& start,
        gslPoint& end,
        gslPoint& text,
        gdrPositionEnum& pos) const;
    bool LeaderLines(double grid, gslPoint& start1,
        gslPoint& end1,
        gslPoint& start2,
        gslPoint& end2) const;

    virtual bool IsOutOfDate()const;
    virtual void Regenerate();

    virtual void Scale(double scale);

    virtual void Transform(const gslMatrix& xform);

    virtual void SetTextPoint(const gslPoint& textpt);
    virtual QString GetUpdatedText(const QString& valText)const;
    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();


    //new database intreface functions
    void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);
    skcDimRad(const clsReadVisitor& rv);//new constructor for database

protected:

private:
    bool            SetCurveType();
    void	        CalcCenter();
    void            CalcArrowPtAndRadialLength();
    void            RecalculateTextPt();

    const skcGeom* _radial_geom;
    int             _radialGeomId;
    double          _leader_angle;
    skcDimRadDimType _dimtype;

    //variables for cashing the data
    gslPoint       _center_pt;
    gslPoint       _arrow_pt;
    gslPoint       _text_pt;
    curveType       _curve_type;
    double          _radial_length;
private:
    clsUid m_ClsUid;
};

#endif  // #ifdef DimRad_h