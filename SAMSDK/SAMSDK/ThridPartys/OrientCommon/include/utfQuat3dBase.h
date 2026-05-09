#ifndef utfQuat3dBase_h
#define utfQuat3dBase_h

// Begin local includes
#include <utfResEnum.h>

// Forward declarations
class aioostream;
class gslMatrix;
class gslVector;

// NOTE: Last value in quaternion is the scalar

template <class T> class utfQuat3dBase  
{
public:
    // constructors
    utfQuat3dBase( T* data); 

    void setIdentity();

    void cosines( T cosines[3][3] ) const;

    static resDataTypeEnm type() {return res_QUATERNION_3D;}
    static unsigned int numComponents() {return 4;}

    //
    void inverse( T inverse[4] ) const;
    void mult( const T quat[4], T product[4] ) const;
    void toVector( T vector[3] ) const;

    // local directions of surface in space
    // 3-axis of plane returned; 1 & 2 according to *this quat
    bool projectOn( const gslVector& planeVec,
                    unsigned int twoAxisIndex=1,
                    double projectionTolCosine=0.866 );


    void Print(aioostream&, int=0) const;

    // rotation matrix 
    inline T R11() const; // x-axis
    inline T R12() const;
    inline T R13() const;

    inline T R21() const; // y-axis
    inline T R22() const;
    inline T R23() const;

    inline T R31() const; // z-axis
    inline T R32() const;
    inline T R33() const;

    //
    void set( const gslVector& xAxis,
              const gslVector& yAxis,
              const gslVector& zAxis );
    void set( const gslMatrix& trans );

private:
    //
    T* m_data;
};


/////////////////////////////////////////

template <class T>
utfQuat3dBase<T>::utfQuat3dBase( T* data )  
    : m_data( data )
{}

/////////////////////////////////////////

template <class T>
inline T
utfQuat3dBase<T>::R11() const
{
    return m_data[0]*m_data[0] - m_data[1]*m_data[1] 
         -  m_data[2]*m_data[2] + m_data[3]*m_data[3];
}

template <class T>
inline T
utfQuat3dBase<T>::R12() const
{ 
    return (m_data[0]*m_data[1] + m_data[2]*m_data[3]) * 2.0;
}

template <class T>
inline T
utfQuat3dBase<T>::R13() const
{ 
    return (m_data[0]*m_data[2] - m_data[1]*m_data[3]) * 2.0;
}

template <class T>
inline T
utfQuat3dBase<T>::R21() const
{ 
    return (m_data[0]*m_data[1] - m_data[2]*m_data[3]) * 2.0;
}

template <class T>
inline T
utfQuat3dBase<T>::R22() const
{ 
    return -m_data[0]*m_data[0] + m_data[1]*m_data[1] - m_data[2]*m_data[2] + m_data[3]*m_data[3];
}

template <class T>
inline T
utfQuat3dBase<T>::R23() const
{ 
    return (m_data[1]*m_data[2] + m_data[0]*m_data[3]) * 2.0;
}

template <class T>
inline T
utfQuat3dBase<T>::R31() const
{ 
    return (m_data[0]*m_data[2] + m_data[1]*m_data[3]) * 2.0;
}

template <class T>
inline T
utfQuat3dBase<T>::R32() const
{ 
    return (m_data[1]*m_data[2] - m_data[0]*m_data[3]) * 2.0;
}

template <class T>
inline T
utfQuat3dBase<T>::R33() const
{ 
    return -m_data[0]*m_data[0] - m_data[1]*m_data[1] + m_data[2]*m_data[2] + m_data[3]*m_data[3];
}


#endif // utfQuat3dBase_h
