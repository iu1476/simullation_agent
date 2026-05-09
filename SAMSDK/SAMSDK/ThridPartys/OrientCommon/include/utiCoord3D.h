/* -*- mode: c++ -*- */
#ifndef utiCoord3D_h
#define utiCoord3D_h

//
// SECTION: System includes
//

//
// Begin local includes
//

#include <cowCOW.h>
#include <typTypeTag.h>

#include <clsUid.h>
#include <clsIntCOW.h>

//
// SECTION: Forward declarations
//
// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;
//
// SECTION: Class definition for utiCoord3D
//

class utiCoord3D
{
public:
    utiCoord3D();
    utiCoord3D(float  x, float  y, float  z);
    utiCoord3D(const float coord[3]);
    utiCoord3D(const utiCoord3D& copy);

    virtual ~utiCoord3D() {}
    
    inline float  operator[](int index) const;
    inline float& operator[](int index);

    inline utiCoord3D& operator=(const utiCoord3D& rhs);
    
    bool  operator==( const utiCoord3D &rhs ) const;
    bool  operator!=( const utiCoord3D &rhs ) const;

    utiCoord3D&  SetCoord( float  x, float  y, float  z );
    utiCoord3D&  SetCoord( const utiCoord3D& coord );

    ////////////////////////////////////////////////////
    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
    //
    ////////////////////////////////////////////////////

public: // Database interface
    utiCoord3D(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

private:
    float  c[3];

    clsUid m_ClsUid;
};

COWCOW_DECL(utiCoord3D);


//
// SECTION: Inlines
//

inline
utiCoord3D::utiCoord3D()
{
    c[0] = c[1] = c[2] = 0.0;
}

inline
utiCoord3D::utiCoord3D(
    float  x,
    float  y,
    float  z
)
{
    c[0] = x;
    c[1] = y;
    c[2] = z;
}

inline
utiCoord3D::utiCoord3D(
    const float  coord[3]
)
{
    c[0] = coord[0];
    c[1] = coord[1];
    c[2] = coord[2];
}

inline
utiCoord3D::utiCoord3D(
    const utiCoord3D  &copy
)
{
    c[0] = copy.c[0];
    c[1] = copy.c[1];
    c[2] = copy.c[2];
}

inline float
utiCoord3D::operator[](
    int index
) const
{
    return c[index];
}

inline float&
utiCoord3D::operator[](
    int index
)
{
    return c[index];
}

inline utiCoord3D&
utiCoord3D::operator=(
    const utiCoord3D  &rhs
)
{
    if ( &rhs == this ) return  *this;

    c[0] = rhs.c[0];
    c[1] = rhs.c[1];
    c[2] = rhs.c[2];
    return  *this;
}

inline bool
utiCoord3D::operator==(
    const utiCoord3D &rhs
) const
{
    return ( c[0] == rhs.c[0] &&
	     c[1] == rhs.c[1] &&
	     c[2] == rhs.c[2]   );
}

inline bool
utiCoord3D::operator!=(
    const utiCoord3D &rhs
) const
{
    return ! (*this == rhs);
}

inline utiCoord3D&
utiCoord3D::SetCoord(
    float x,
    float y,
    float z
)
{
    c[0] = x;
    c[1] = y;
    c[2] = z;

    return  *this;
}

inline utiCoord3D&
utiCoord3D::SetCoord(
    const utiCoord3D  &coord
)
{
    c[0] = coord.c[0];
    c[1] = coord.c[1];
    c[2] = coord.c[2];

    return  *this;
}

#endif  // #ifdef uti_Coord3D_h
