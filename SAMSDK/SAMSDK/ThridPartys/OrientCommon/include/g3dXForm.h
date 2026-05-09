#ifndef g3dXForm_h
#define g3dXForm_h

//
// SECTION: System includes
//

//
// Begin local includes
//
#include <g3dPoint.h>
#include <g3dVector.h>
//
// Class definition
//

/////////////////////////////
// SECTION: g3dXForm
//
// This is a 4x4 single precision matrix used to store transformations used 
// in computer graphics. The representation is in row major order and the
// transform occurs by pre multiplying the point (or vector) by the matrix:
//
//          Pnew = M*Pold
//
// Various (standard) methods for matrix operations are available on this
// object.

class g3dXForm
{
    friend g3dXForm operator*(const g3dXForm&, const g3dXForm&);

public:

    // Default is the Identity matrix
    g3dXForm();
    g3dXForm(const g3dXForm&);
    g3dXForm(const float m[4][4]);
    g3dXForm(const double m[4][4]);
    ~g3dXForm();

    // Equality tests match matrix elements exactly. No tolerance test is
    // used.
    g3dXForm& operator=(const g3dXForm&);
    int operator==(const g3dXForm&) const;
    int operator!=(const g3dXForm&) const;

    // Important matrix operations. Transpose and Invert function in place so 
    // the object is mutated.
    g3dXForm& operator*=(const g3dXForm&);
    float Determinant() const;
    g3dXForm& Transpose();
    g3dXForm& Invert();

    // We can transform points and vectors. Care must be taken when generating
    // transforms for vectors. However only the underlying graphics code
    // should need to worry about this.
    const g3dXForm& XForm(g3dPoint*, int n = 1) const;
    const g3dXForm& XForm(g3dVector*, int n = 1) const;
    void XForm(g3dPoint&) const;
    void XForm(g3dVector&) const;

    // access to an element of the matrix.
    float& M(int, int);
    const float& GetM(int, int) const;
    void GetTranspose(double[16]) const;

    // Set methods
    g3dXForm& SetM(const float[4][4]);
    g3dXForm& SetM(const double[4][4]);
    const g3dXForm& GetM(float[4][4]) const;
    const g3dXForm& GetM(double[4][4]) const;
    g3dXForm& Set(const g3dVector u, const g3dVector v, const g3dVector n);

    ////////////////////////////////////
    // General purpose transformations:
    //   - SetRotate takes degrees as the argument.
    //   - SetRotate3d takes a full quaternion (x,y,z,q)
    //   - SetRotate2d takes a 2d quaternion (z,q)
    g3dXForm& SetIdentity();
    g3dXForm& SetTranslate(const g3dVector&);
    g3dXForm& SetTranslate(const g3dPoint&);
    g3dXForm& SetScale(float sx, float sy, float sz);
    g3dXForm& SetRotate(float theta, const g3dVector& axis);
    g3dXForm& SetRotate3d(const float  quat3d[4]);
    g3dXForm& SetRotate2d(const float  quat2d[2]);

    g3dXForm& Translate(float tx, float ty, float tz);
    g3dXForm& Translate(g3dPoint& t);
    g3dXForm& Scale(float sx, float sy, float sz);
    g3dXForm& Rotate(float theta, const g3dVector& axis);

    //////////////////////////////////
    // Projections
    g3dXForm& SetPerspectiveProjection(float left,
        float right,
        float top,
        float bottom,
        float Near,
        float Far);
    g3dXForm& SetOrthographicProjection(float left,
        float right,
        float top,
        float bottom,
        float Near,
        float Far);

private:

    float m[16];
};


////////////////////////////
// SECTION: required inlines


inline g3dXForm&
g3dXForm::SetIdentity()
{
    m[1] = m[2] = m[3] = m[4] = m[6] = m[7] = 0.0;

    m[8] = m[9] = m[11] = m[12] = m[13] = m[14] = 0.0;

    m[0] = m[5] = m[10] = m[15] = 1.0;

    return *this;
}


inline void
g3dXForm::XForm(g3dPoint& p) const
{
    float x = p.GetX(), y = p.GetY(), z = p.GetZ(), w = p.GetW();

    p.X() = m[0] * x + m[1] * y + m[2] * z + m[3] * w;
    p.Y() = m[4] * x + m[5] * y + m[6] * z + m[7] * w;
    p.Z() = m[8] * x + m[9] * y + m[10] * z + m[11] * w;
    p.W() = m[12] * x + m[13] * y + m[14] * z + m[15] * w;
}

inline void
g3dXForm::XForm(g3dVector& v) const
{
    float x = v.GetX(), y = v.GetY(), z = v.GetZ();

    v.X() = m[0] * x + m[1] * y + m[2] * z;
    v.Y() = m[4] * x + m[5] * y + m[6] * z;
    v.Z() = m[8] * x + m[9] * y + m[10] * z;
}


inline g3dXForm&
g3dXForm::Translate(g3dPoint& t)
{
    t.HNormalize();
    return Translate(t.GetX(), t.GetY(), t.GetZ());
}

#endif  // #ifdef g3d_XForm_h
