/* -*- mode: c++ -*- */
#ifndef skcGeomFactory_h
#define skcGeomFactory_h

// Begin local includes

#include <gslPoint.h>
#include <gslMatrix.h>
#include <cowListInt.h>
#include <skcEntity.h>
#include <caxStruct.h>
#include <skcSketch.h>
#include <QString>
//
// Class definitions/

class skcGeom;
class skcVertex;
class omiBlkBitVect;

class skcGeomFactory
{
public:
    skcGeomFactory(skcSketch*, skcSearchVertexType stype = skc_PreferForeground);

    int CreateSpot(const gslPoint& p1, skcDrawType dtype = skc_CONSTRUCTION);

    bool GetOrCreateVertex(const gslPoint& pt, skcDrawType dtype, skcVertex*& vert, int& vert_id, bool skip_adding_req_const = false,
        int* old_vert_id = NULL);

    int CreateLine(const gslPoint& p1, const gslPoint& p2, skcDrawType dtype = skc_FOREGROUND, bool compareGeom = false);
    int CreateConstructionLine(const gslPoint& p1, const gslPoint& p2);

    int CreateCircle(const gslPoint& p1, const gslPoint& p2, skcDrawType dtype = skc_FOREGROUND, bool compareGeom = false);
    int CreateConstructionCircle(const gslPoint& p1, const gslPoint& p2);

    int CreateArcCSE(const gslPoint& p1, const gslPoint& p2,
        const gslPoint& p3, bool dir, skcDrawType dtype = skc_FOREGROUND, bool compareGeom = false);

    int CreateArcThreePoints(const gslPoint& p1, const gslPoint& p2,
        const gslPoint& p3, skcDrawType dtype = skc_FOREGROUND, bool compareGeom = false);

    int CreateArcSE(const gslPoint& p1, const gslPoint& p2,
        const gslVector& dirn, skcDrawType dtype = skc_FOREGROUND, bool compareGeom = false);

    int CreateEllipse(const gslPoint& p1, const gslPoint& p2,
        const gslPoint& p3, skcDrawType dtype = skc_FOREGROUND, bool compareGeom = false);

    int CreateEllipticalArc(const gslPoint& p1, const gslPoint& p2,
        const gslPoint& p3, gslVector majorAxis, double radiusRatio, bool isclockwise = false, skcDrawType dtype = skc_FOREGROUND, bool compareGeom = false);

    int CreateSpline(const gslPoint* pts, int num_points, skcDrawType dtype = skc_FOREGROUND, bool compareGeom = false);

    int CreateNurb(const gslPoint& p1, const gslPoint& p2, caxEDGE& edge1, skcDrawType dtype = skc_FOREGROUND, bool compareGeom = false);

    int CreateNurb(const gslPoint* pts, int num_points, skcDrawType dtype = skc_FOREGROUND, bool compareGeom = false);

    bool CreateRectangle(const gslPoint& cornerPoint1,
        const gslPoint& cornerPoint3,
        double gridAngle);

    int CreateFillet(skcGeom* geom1,
        skcGeom* geom2,
        gslPoint nearPt1,
        gslPoint nearPt2,
        double radius,
        QString& error);

    int CreateFromAcis(caxEDGE* _edge, skcDrawType dtype = skc_FOREGROUND);

    bool CreateOffset(const omiBlkBitVect& geom_ids, double offset_distance,
        bool onYourLeft, bool filletCorners, skcDrawType dtype = skc_FOREGROUND);

    void SetCompareGeom(bool tf);
    bool GetCompareGeom() { return _compareGeom; }
private:

    skcVertex* CreateVertex(const gslPoint& p1, skcDrawType dtype = skc_FOREGROUND);

    void DeleteConstraintsOnVertex(const omiBlkBitVect& vertIds);

    // if vertex is shared by the 2 geoms, 
    // give each geom a new vertex, keep old
    // vertex.
    void DistributeVertexToGeoms(skcVertex* vtx,
        skcGeom* geom1,
        skcGeom* geom2,
        skcVertex** new_vtx1, // returned
        skcVertex** new_vtx2); // returned

// function is used to distribute shared vertex between the geometry
// on which fillet is created and the geometry on which fillet is not created
    void DistributeSharedVertex(skcVertex* vtx, skcGeom* geom,
        skcVertex** new_vtx);

private:
    skcSketch* _sketch; // 0, 0
    skcSearchVertexType _stype; // 8, 2
    bool _compareGeom; // 12

};

#endif