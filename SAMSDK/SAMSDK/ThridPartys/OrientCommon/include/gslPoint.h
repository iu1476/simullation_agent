/* -*- mode: c++ -*- */
#ifndef gslPoint_h
#define gslPoint_h

//
// Includes
//


// Begin local includes
#include <typTypeTag.h>
#include <cowCOW.h>
#include <clsxo1DArrayList.h>
#include <clsIntCOW.h>
#include <clsUid.h>

class gslMatrix;
class gslStLine;
class gslSegment;
class gslVector;
class gslPlane;

class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

//
// Constants
//

//
// Class definition
//
class gslPoint
{
public:
// Constructors, Destructor

    gslPoint(): _x(0.0),_y(0.0),_z(0.0){}

    gslPoint(const double x, const double y, const double z)
      :_x(x),_y(y),_z(z){}

    /// At midpoint of 2 points
    gslPoint(const gslPoint& p1, const gslPoint& p2);

    gslPoint(const gslPoint& p1, double coeff1, 
	      const gslPoint& p2, double coeff2);

    // needed for messaging

// Operators 

    bool operator==(const gslPoint&) const;
    bool operator!=(const gslPoint&) const;
    bool operator<(const gslPoint&) const;
    bool operator>(const gslPoint&) const;
    bool operator>=(const gslPoint&) const;
    void operator-() { _x = -_x ; _y = -_y; _z = -_z; }
    gslPoint operator-(const gslVector& vec) const;
    gslVector operator-(const gslPoint& pnt) const;
    gslPoint operator+(const gslVector& vec) const;
    double operator[](uint) const;
    double& operator[](uint);

// Member functions
    void SetPos (const gslPoint& point) {
        _x =point._x; _y =point._y; _z =point._z;
    }
    double& X () { return _x; }
    double& Y () { return _y; }
    double& Z () { return _z; }

    double GetX () const { return _x; }
    double GetY () const { return _y; }
    double GetZ () const { return _z; }

	void GetPoint(double* ptCoords);

    double GetDistance(const gslPoint&) const;
    double GetDistance(const gslStLine&) const;
    double GetDistance(const gslSegment&, gslPoint& res) const;
    double GetDistance(const gslPlane&) const;
    double GetSignedDistance(const gslPlane&) const;
    double GetDistance(const gslPlane&, const gslVector& dir) const;

    double SquaredDistance(const gslPoint&) const;

    /// Get distance to a triangle
    double GetDistance(const gslPoint&, const gslPoint&, 
			const gslPoint&) const;
    bool IsOn(const gslPoint&) const;
    bool IsOn(const gslStLine&) const;
    bool IsOn(const gslPlane&) const;

    gslPoint PointAtDistInDirection(double iDistance, const gslVector& iDir) const;

    // parm is the signed distance from PointOn() to result
    // which is equivalent to parametrization with Direction() being uint
    gslPoint ProjectOn(const gslStLine&, double& parm) const;

    ///Project on segment along direction dir, returns FALSE if no intersecting
    bool RayIntersect(const gslPoint& p1, const gslPoint& p2,
                      const gslVector& dir, // direction
                      gslPoint& res, // result
                      double bary[2]) const; // barycentric coords of res

    bool RayIntersect(const gslVector&, // direction
		      const gslPlane&,	//plane
		      gslPoint&) const; // result

    gslPoint ProjectOn(const gslPlane&) const;

    /// Returns TRUE if on segment
    bool ProjectOn(const gslSegment&, // segment
		   gslPoint&, double& parm) const;    // result pnt and parm

    bool ProjectOn(const gslSegment&, double tol, 
                   gslPoint&, double& parm) const;    // result pnt and parm

    /// Returns TRUE if on triangle, bary is barycentric coords of res
    bool ProjectOn(const gslPoint& p1, const gslPoint& p2, // segment
		   const gslPoint& p3, gslPoint& res, 
		   double bary[]) const;    

    void Transform (const gslMatrix&);
    void Draw () const;

    typTypeTag DynTypeId() const;
    static typTypeTag TypeId();


public: // Database interface
    gslPoint(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

protected:

    double _x, _y, _z;

private:
    clsUid m_ClsUid;
    
public:
    // Finds barycentric coords of this on segment p1, p2
    bool Bary(const gslPoint& p1, const gslPoint& p2, double bary[2]) const;

    // Finds barycentric coords of this on triangle p1, p2, p3
    bool Bary(const gslPoint& p1, const gslPoint& p2, const gslPoint& p3, 
	      double bary[3]) const;

};

CLSxo1DARRAYLIST_DECL(gslPoint, gslArrayPoint);

COWCOW_DECL(gslPoint);

#endif  // #ifdef Point_h
