/* -*- mode: c++ -*- */
#ifndef gslMatrix_h
#define gslMatrix_h

//
// Includes
//

// Begin local includes


#include <typTypeTag.h>
#include <cow2DArrayDouble.h>
#include <cowCOW.h>

class gslPoint;
class gslVector;

//
// Class definition
//

class gslMatrix
{
public:

    // Constructors, Destructor

    // initializes to identity
    gslMatrix();

// Operators 

    bool operator==(const gslMatrix&) const;
    bool operator!=(const gslMatrix&) const;

// Member functions

    // fill diagonal with 1, rest with 0
    void FillIdentity ();

    // returns true for an identity matrix
    bool IsIdentity() const;

    // transform points and vectors
    void Transform(gslPoint&) const;
    void Transform(gslVector&) const;

    gslPoint NewOrigin() const;
    gslVector NewXAxis() const;
    gslVector NewYAxis() const;
    gslVector NewZAxis() const;
    gslVector NewAxis(uint axis) const;

    // set the translation vector. Rotation components are left intact
    void SetTranslation (const gslVector& t);
    void GetTranslation (gslVector& t) const; 

    void SetRow (uint row, const gslVector& t);
    void SetColumn (uint column, const gslVector& t);

    // set the three (covariant) vectors of the rotation
    // Translation components are left intact
    void SetRotationVectors (const gslVector& xaxis,
			const gslVector& yaxis,
			const gslVector& zaxis);

    // get the angles of rotation about X, Y, Z
    // rotations performed in that order would give same matrix
    void GetRotationAngles (double& x, 
			    double& y, 
			    double& z)  const;

    // compute the matrix that rotates of the given angle about the 
    // given axis
    void AxisRotation( const gslPoint& point,
		       const gslVector& direction,
		       const double radians);
    void AxisRotation( const gslVector& direction,
		       const double radians);

    // inverse of above
    void GetAxisRotation(gslPoint& point,
			 gslVector& direction,
			 double& radians) const;

    // invert the translation and rotation
    gslMatrix InverseRigidTransform () const;

    // concatenate given matrix with this
    void Concatenate (const gslMatrix&);

  //  get array (matches constructors to g3d)
    void AsArray(double m[4][4]) const;
	const double* GetCArray() const { return _m;}
protected:

    void From2DArray( const cow2DArrayDouble &arr, int isIdentity );
    void To2DArray( cow2DArrayDouble *arr ) const;

private:
    // stored as column vectors (translation is fourth column)
    double _m[16];
    // maintained by program (1: identity, 
    //                        0: not identity
    //                        gsl_RECOMPUTE: not yet set)
    int _is_identity;
};

COWCOW_DECL(gslMatrix);


#endif  // #ifdef Matrix_h



