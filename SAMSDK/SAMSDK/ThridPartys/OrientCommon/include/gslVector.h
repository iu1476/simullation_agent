/* -*- mode: c++ -*- */
#ifndef gslVector_h
#define gslVector_h

//
// Includes
//


// Begin local includes
#include <cowList.h>
#include <gslPoint.h>

class gslMatrix;
class gslPlane;

//
// Constants
//

//
// Class definition
//
class gslVector
{

    bool Intersection(const gslVector& v1,
        const gslPoint& p1,
        const gslVector& v2,
        const gslPoint& p2,
        gslPoint&);

public:

    // Constructors, Destructor

        // unit vector aligned with Z-axis
    gslVector() :_x(0.0), _y(0.0), _z(1.0), _magnitude(1.0) {}


    // vector from 3 reals
    gslVector(const double x, const double y, const double z)
        :_x(x), _y(y), _z(z), _magnitude(-1.0) {}


    // vector from 1st point to 2nd one
    gslVector(const gslPoint&, const gslPoint&);

    // unit normal to plane through 3 points, (0,0,0) if degenerate
    gslVector(const gslPoint&,
        const gslPoint&,
        const gslPoint&);

    // needed for messaging

// Operators 

    bool operator==(const gslVector&) const;
    bool operator!=(const gslVector&) const;
    gslVector operator-(const gslVector& vec) const;
    gslVector operator+(const gslVector& vec) const;
    gslVector operator*(const double) const;
    double operator[](uint) const;
    double& operator[](uint);

    // Member functions

    void Negate();

    double DeltaX() const { return _x; }
    double DeltaY() const { return _y; }
    double DeltaZ() const { return _z; }

    double UnitX() const {
        return (Length() ? _x / _magnitude : 0);
    }
    double UnitY() const {
        return (Length() ? _y / _magnitude : 0);
    }
    double UnitZ() const {
        return (Length() ? _z / _magnitude : 0);
    }

    double Length() const {
        if (_magnitude < 0.0)
            ComputeMagnitude();
        return (_magnitude);
    }

    double LengthSq() const {
        if (_magnitude < 0.0)
            return _x * _x + _y * _y + _z * _z;
        return _magnitude * _magnitude;
    }

    void Set(double x, double y, double z );

    double DotProduct(const gslVector&) const;
    gslVector CrossProduct(const gslVector&) const;
    double TripleProduct(const gslVector& v2,
        const gslVector& v3) const;

    void Scale(const double);
    bool Normalize(void);
    bool Normalize(const double len_tol);
    gslVector NormalizedCopy(void) const;
    gslVector ScaledCopy(const double) const;
    //tolerance is equal to angular tolerance
    bool IsOn(const gslVector&, const double TOL = 10E-10)const;
    bool IsOrthogonal(const gslVector&) const;
    gslVector AnyOrthogonalUnit() const;
    gslVector BestAlignedOrthogonalUnit() const;
    gslVector ProjectOn(gslPlane& plane) const;
    double AngleWith(const gslVector& vect, bool both_unit) const;
    double AngleWith(const gslVector& vect, bool both_unit, gslVector& norm_dir) const;
    bool AngleBetween(gslVector vec1, gslVector vec2, double& angle);

    void RotateAndTransform(const gslMatrix&);

    // methods to test whether two vector have the same direction
    // and whether they are parallel (same direction or opposite direction)
    bool SameDirection(const gslVector&, const double TOL = 10E-6)const;
    bool IsParallel(const gslVector&, const double TOL = 10E-6)const;

protected:

    void FromCoordinates(double x, double y, double z, double magnitude);
    void ToCoordinates(double& x, double& y, double& z, double& magnitude) const;

private:
    void ComputeMagnitude() const;

    // the stored values are the raw values (not normalized)
    double _x, _y, _z;

    // the Euclidean norm of the vector
    mutable double _magnitude;
};

COWLIST_DECL(gslVector, gslArrayVector);

#endif  // #ifdef Vector_h
