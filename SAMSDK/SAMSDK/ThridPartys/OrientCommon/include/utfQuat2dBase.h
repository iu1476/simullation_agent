#ifndef utfQuat2dBase_h
#define utfQuat2dBase_h

// Begin local includes
#include <utfResEnum.h>

// Forward declarations
class aioostream;
class gslMatrix;
class gslVector;

// NOTE: Last value in quaternion is the scalar

template <class T> class utfQuat2dBase  
{
public:
    // constructors
    utfQuat2dBase( T* data); 

    void setIdentity();

    void cosines( T cosines[3][3] ) const;

    static resDataTypeEnm type() {return res_QUATERNION_2D;}
    static unsigned int numComponents() {return 2;}

    //
    void inverse(T inverse[2] ) const;
    void mult( const T quat[2], T product[2] ) const;
    void toVector( T vec[3]) const;

    // local directions of surface in space
    // 3-axis of plane returned; 1 & 2 according to *this quat
    bool projectOn( const gslVector& planeVec,
                    unsigned int twoAxisIndex=1,
                    double projectionTolCosine=0.866 );

    void Print(aioostream&, int=0) const;

    // rotation matrix 
    inline T R11_2d() const;
    inline T R12_2d() const;

    inline T R21_2d() const;
    inline T R22_2d() const;

    inline T R33_2d() const;


    //
    void set( const gslVector& xAxis,
              const gslVector& yAxis );
    void set( const gslMatrix& trans );

private:
    //
    T* m_data;
};



////////////////
template <class T>
inline
utfQuat2dBase<T>::utfQuat2dBase( T* data )  
    : m_data(data)
{}

////////////////

template <class T>
inline T
utfQuat2dBase<T>::R11_2d() const
{ 
    return 1.0 - 2.0 * (m_data[0] * m_data[0]);
}

template <class T>
inline T
utfQuat2dBase<T>::R12_2d() const
{ 
    return 2.0 * ( m_data[1] * m_data[0]);
}

template <class T>
inline T
utfQuat2dBase<T>::R21_2d() const
{ 
    return 2.0 * (-m_data[1] * m_data[0]);
}

template <class T>
inline T
utfQuat2dBase<T>::R22_2d() const
{ 
    return 1.0 - 2.0 * (m_data[0] * m_data[0] );
}

template <class T>
inline T
utfQuat2dBase<T>::R33_2d() const
{ 
    return 1.0;
}


#endif // utfQuat2dBase_h
