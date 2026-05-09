/* -*- mode: c++ -*- */
#ifndef skcKGeomIntObj_h
#define skcKGeomIntObj_h

//
// Begin Local Includes
//
#include <omuInterfaceObj.h>
#include <gslPoint.h>

class skcKSketchIntObj;
class skcGeom;
class skcSketch;
//
// Class definition
//

class skcKGeomIntObj : public omuInterfaceObj
{
public:
    // Constructors, Destructor

    skcKGeomIntObj(const QString& modelName, 
        uint sketchid, 
        int id,
        bool point_given = false,
        const gslPoint in_point = gslPoint()
    );
    ~skcKGeomIntObj();
    skcKGeomIntObj(const skcKGeomIntObj&);
    static const char* TypeName();    // used for dynamic typing.

    //
    // Retrieve, fetch the object from its catalog
    //
    const skcGeom* ConstGet();
    int Id() const { return geomid; };
    const skcSketch* ParentSketch() const;
    virtual  omuPrimitive* Copy() const;
    virtual QString FullRepr() const;
    virtual omuPrimitive* GetSize(omuArguments& args) const;
    virtual omuPrimitive* GetPointAtDistance(omuArguments& args) const;
    omuPrimitive* GetID() const;
    omuPrimitive* GetVertices()const;
    omuPrimitive* PointOn()const;
    omuPrimitive* Type() const;
    omuPrimitive* CurveType() const;
protected:

private:
    QString   modelName;
    uint       sketchId; // 600, 150
    int        geomid; // 604, 151
    QString _repr; // 608, 76; 616, 77
    gslPoint _point; // 624
    bool _has_point; // 664
};

#endif  // #ifdef skcKGeomIntObj_h