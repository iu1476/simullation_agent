/* -*- mode: c++ -*- */
#ifndef skcDimFactory_h
#define skcDimFactory_h

// Begin local includes

#include <skcSketch.h>
#include <skcRelation.h>
#include <skcVertex.h>
#include <skcEntity.h>
#include <skcGeom.h>
#include <skcLine.h>
#include <skcConstraint.h>
#include <skcDimRad.h>

//End local includes

//
// Class definitions/
class QString;


class skcDimFactory
{
public:
    skcDimFactory(skcSketch*);
    ///dimensions
    int CreateObliqueDimension(const skcVertex* v1, const skcVertex* v2, gslPoint textPoint, bool isReference);
    int CreateHorizontalDimension(const skcVertex* v1, const skcVertex* v2, gslPoint textPoint, bool isReference);
    int CreateVerticalDimension(const skcVertex* v1, const skcVertex* v2, gslPoint textPoint, bool isReference);

    int CreateRadialDimension(const skcGeom* g1, gslPoint textPoint, skcDimRadDimType type, bool isReference);
    int CreateAngularDimension(const skcGeom* l1, const skcGeom* l2, gslPoint textPoint, bool isReference);
    int CreateDistanceDimension(const skcEntity* ent1, const skcEntity* ent2, gslPoint textPoint, bool isReference);
    /// dimensions without text point
    int CreateObliqueDimension(const skcVertex* v1, const skcVertex* v2, bool isReference);
    int CreateRadialDimension(const skcGeom* g1, skcDimRadDimType type, bool isReference);
    int CreateAngularDimension(const skcGeom* l1, const skcGeom* l2, bool isReference);
    int CreateDistanceDimension(const skcEntity* ent1, const skcEntity* ent2, bool isReference);


    ///constraints
    int CreateConstraint(const skcEntity* e1, const skcEntity* e2,
        skcConstraintType consType, bool internal = false,
        double hpar1 = -1.0, double hpar2 = -1.0, bool autoCons = false);
    int CreateConstraint(const skcEntity* e1, const skcEntity* e2,
        const skcEntity* e3, skcConstraintType consType,
        bool internal = false);
    int CreateEqualLengthConstraint(const skcVertex* v1, const skcVertex* v2,
        const skcVertex* v3, skcVertex* v4,
        bool internal = false);

    int CreateConstraint(const skcEntity* e1, skcConstraintType consType,
        bool internal = false);
    int AddConstraintInSketch(skcConstraint* con);

    /// Parameter
    bool AddParameter(const QString& name, const QString& previous, const QString& dimPath,
        const QString& expression, QString& errorString);

    ///functions to calculate default text point
    gslPoint GetRadialDimDefaultTextPoint(const skcGeom* g1, skcDimRadDimType type);
    gslPoint GetAngularDimDefaultTextPoint(const skcGeom* l1, const skcGeom* l2);
    gslPoint GetOblDimDefaultTextPoint(const skcVertex* v1, const skcVertex* v2);
    gslPoint GetDistanceDimDefaultTextPoint(const skcEntity* ent1, const skcEntity* ent2);

private:
    skcSketch* _sketch; // 0, 0
};

#endif