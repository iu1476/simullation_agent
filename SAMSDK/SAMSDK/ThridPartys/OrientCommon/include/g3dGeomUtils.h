/* -*- mode: c++ -*- */
#ifndef g3dGeomUtils_h
#define g3dGeomUtils_h

//
// Begin Local Includes
//
#include <g3dPoint.h>
#include <g3dVector.h>
#include <g3dTypes.h>
#include <cowList.h>
//
// SECTION: Forward Declarations
//
#define SAM_G3D_ERROR_MARGIN                   1e-5
#define SAMGMax(x,y)                           (((x)>(y)) ? (x) : (y) )
#define SAMGMin(x,y)                           (((x)<(y)) ? (x) : (y) )
#define SAMGValueIsZero(x,error)               ( fabs(x) < (error) )
#define SAMGValueBetween(x,mn,mx,error)        ( (x) >= ((mn)-(error)) && (x) <= ((mx)+(error)) )
#define SAMGValueLessEqualThan(x,val,error)    ( (x) <= ((val)+(error)) )
#define SAMGValueGreaterEqualThan(x,val,error) ( (x) >= ((val)-(error)) )
#define SAMGValueLessThan(x,val,error)         ( (x) < (val) )
#define SAMGValueGreaterThan(x,val,error)      ( (x) > (val) )
#define SAMGVectorIsNull(v,error)              ( SAMGValueIsZero(v.GetX(),error) && SAMGValueIsZero(v.GetY(),error) &&  SAMGValueIsZero(v.GetZ(),error) ) 

//
// SECTION: Class definition
//
class g3dStorage
{
    friend g3dStorage g3dCross(const g3dStorage&, const g3dStorage&);
    friend double g3dDot(const g3dStorage&, const g3dStorage&);
    friend double g3dTripleProduct(const g3dStorage&, const g3dStorage&, const g3dStorage&);
    friend double g3dMagnitude(const g3dStorage&);
    friend void g3dNormalize(g3dStorage&);
    friend void g3dProjectOn(const g3dStorage& planeVect, const g3dStorage& projectVect,
        g3dStorage& output);
    friend double g3dAngleWith(const g3dStorage& vec1, const g3dStorage& vec2,
        bool norm, double TOLERANCE);

public:
    g3dStorage() : m_x(0.0), m_y(0.0), m_z(0.0) {}
    g3dStorage(double x, double y, double z)
        : m_x(x), m_y(y), m_z(z) {}
    g3dStorage(const g3dStorage& copy)
        : m_x(copy.m_x), m_y(copy.m_y), m_z(copy.m_z) {}
    g3dStorage(const g3dStorage& obj1, const g3dStorage& obj2)
        : m_x(obj1.m_x - obj2.m_x),
        m_y(obj1.m_y - obj2.m_y),
        m_z(obj1.m_z - obj2.m_z) {}
    ~g3dStorage() {}

    double GetX() const { return m_x; }
    double GetY() const { return m_y; }
    double GetZ() const { return m_z; }

    double& X() { return m_x; }
    double& Y() { return m_y; }
    double& Z() { return m_z; }

    void Set(double x, double y, double z)
    {
        m_x = x; m_y = y; m_z = z;
    }
    void Set(const g3dStorage& obj)
    {
        m_x = obj.m_x; m_y = obj.m_y; m_z = obj.m_z;
    }
    void Set(const g3dStorage& obj1, const g3dStorage& obj2)
    {
        m_x = obj1.m_x - obj2.m_x;
        m_y = obj1.m_y - obj2.m_y;
        m_z = obj1.m_z - obj2.m_z;
    }

    g3dStorage& operator=(const g3dStorage& rhs)
    {
        m_x = rhs.m_x; m_y = rhs.m_y; m_z = rhs.m_z; return *this;
    }
    bool operator==(const g3dStorage& rhs) const
    {
        return (m_x == rhs.m_x && m_y == rhs.m_y && m_z == rhs.m_z);
    }
    bool operator!=(const g3dStorage& rhs) const
    {
        return !(*this == rhs);
    }

    g3dStorage& operator+=(const g3dStorage& rhs)
    {
        m_x += rhs.m_x; m_y += rhs.m_y; m_z += rhs.m_z; return *this;
    }
    g3dStorage& operator-=(const g3dStorage& rhs)
    {
        m_x -= rhs.m_x; m_y -= rhs.m_y; m_z -= rhs.m_z; return *this;
    }
    g3dStorage& operator*=(double t)
    {
        m_x *= t; m_y *= t; m_z *= t; return *this;
    }
    // WARNING: The following does NOT check the arg against 0.0
    g3dStorage& operator/=(double t)
    {
        double invt = 1.0 / t;
        m_x *= invt; m_y *= invt; m_z *= invt;
        return *this;
    }

private:
    double m_x, m_y, m_z;
};

class g3dGeomUtils
{
public:
    static bool LinePointIntersection(
        const g3dStorage& l0,
        const g3dStorage& l1,
        const g3dStorage& p,
        double& k,
        bool isLineSegment = true);

    static bool LineLineIntersection(
        const g3dStorage& l0,
        const g3dStorage& l1,
        const g3dStorage& q0,
        const g3dStorage& q1,
        double t[2],
        double w[2],
        int& intNumb,
        bool isLineSegment1 = true,
        bool isLineSegment2 = true);

    static bool LineLineIntersection(
        const g3dPoint& l0,
        const g3dPoint& l1,
        const g3dPoint& q0,
        const g3dPoint& q1,
        double t[2],
        double w[2],
        int& intNumb,
        bool isLineSegment1 = true,
        bool isLineSegment2 = true);

    static bool LineTriIntersection(
        const g3dStorage& l0,
        const g3dStorage& l1,
        const g3dStorage& t0,
        const g3dStorage& t1,
        const g3dStorage& t2,
        double t[2],
        double u[2],
        double w[2],
        int& intNumb,
        bool isLineSegment = true);

    static bool EqualPoint(
        const g3dStorage& p1,
        const g3dStorage& p2,
        double errorVal);

    static bool EqualValue(
        double val1,
        double val2,
        double errorVal);

    static bool PointInPlane(
        const g3dStorage& p,
        const g3dStorage& p0,
        g3dStorage r,
        g3dStorage s,
        double& u,
        double& w);

    static bool LinePlaneIntersection(
        const g3dStorage& l0,
        const g3dStorage& l1,
        const g3dStorage& p0,
        g3dStorage r,
        g3dStorage s,
        double tVal[2],
        double uVal[2],
        double wVal[2],
        int& intNumb);

    static bool RangeOfPolygon(
        const g3dListPoint& aArea,
        g3dPoint& rBotLeft,
        g3dPoint& rTopRight);

    static g3dClipResultEnum ClipLineToRect2D(
        const g3dPoint& rBotLeft,
        const g3dPoint& rTopRight,
        const g3dPoint& pt1,
        const g3dPoint& pt2,
        g3dPoint& pos1,
        g3dPoint& pos2);

    static g3dClipResultEnum ClipLineToPolygon2D(
        const g3dListPoint& aPoly,
        const g3dPoint& p1,
        const g3dPoint& p2,
        g3dListPoint& aClippedVerts,
        const g3dPoint* prBotLeft = NULL,	// Range of poly (optional)
        const g3dPoint* prTopRight = NULL);

    static bool ClipLinestringToRect2D(
        const g3dPoint& rBotLeft,
        const g3dPoint& rTopRight,
        const g3dListPoint& aInVerts,
        uint& nCurPos,
        g3dListPoint& aOutVerts);

    static bool ClipLinestringToPolygon2D(
        const g3dListPoint& aPoly,
        const g3dListPoint& aLineStr,
        uint& nCurPos,
        g3dListPoint& aOutVerts,
        const g3dPoint* prBotLeft = NULL,	// Range of poly (optional)
        const g3dPoint* prTopRight = NULL);

    static bool PointInPolygon2D(
        const g3dListPoint& aPoly,
        const g3dPoint& pVert,
        const g3dPoint* prTopRight = NULL);	// Max range of poly (optional)

        // Determine if/how two polygons intersect
    static g3dClipResultEnum IntersectLinePolygon2D(
        const g3dListPoint& aPoly,
        const g3dPoint& p1,
        const g3dPoint& p2,
        const g3dPoint* prBotLeft = NULL,	// Range of aPoly (optional)
        const g3dPoint* prTopRight = NULL);

    static g3dClipResultEnum IntersectPolygonPolygon2D(
        const g3dListPoint& aPoly, 	    	// Arbitrary polygon
        const g3dListPoint& aPoly2,	    	// Triangle or quad (convex) polygon
        const g3dPoint* prBotLeft = NULL,	// Range of aPoly (optional)
        const g3dPoint* prTopRight = NULL);

    static bool PointsCollinear(const g3dStorage& pt1,
        const g3dStorage& pt2,
        const g3dStorage& pt3);

    static void setTolerance(double tol);
    static double getTolerance();

protected:

    static bool ParallelLineIntersection(
        const g3dStorage& l0,
        const g3dStorage& l1,
        const g3dStorage& q0,
        const g3dStorage& q1,
        double t[2],
        double w[2],
        int& intNumb,
        bool isLineSegment1 = true,
        bool isLineSegment2 = true);

    static double g3dVectorNorm(
        const g3dVector& v1);

    static g3dVector g3dNormalizeVector(
        const g3dVector& v);

    static double g3dUtilDot(
        const g3dVector& v1,
        const g3dVector& v2);

    static g3dVector g3dUtilCross(
        const g3dVector& v1,
        const g3dVector& v2);

    static int DoLinesCross2D(
        const g3dPoint& p1,
        const g3dPoint& p2,
        const g3dPoint& p3,
        const g3dPoint& p4,
        double* lambda = NULL,
        double* invlambda = NULL);

    static double m_tolerance;
};

COWLIST_DECL(g3dStorage, g3dStorageList);

#endif  // #ifdef g3dGeomUtils_h