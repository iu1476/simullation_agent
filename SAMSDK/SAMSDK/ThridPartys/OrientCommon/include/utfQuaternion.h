#ifndef utfQuaternion_h
#define utfQuaternion_h

// Begin local includes
#include <utfEngineeringData.h>
#include <utfQuat3dBase.h>
#include <utfQuat2dBase.h>
#include <utfVector.h>

#include <cow2DArray.h>
// End local includes

// Forward declarations
class aioostream;
class gslMatrix;
class gslVector;

// NOTE: Last value in quaternion is the scalar

template <class T>
class utfQuaternion: public utfEngineeringData<T>
{
public:
    // constructors taking quat values
    utfQuaternion( resDataTypeEnm type,
                    const cowList<T>& data);
    utfQuaternion( resDataTypeEnm type,
                    const T* data);
    utfQuaternion( resDataTypeEnm type,
                    T* data); // inplace; does not adopt data
    // constructors taking cosine matrix
    utfQuaternion( resDataTypeEnm type,
                    const cow2DArray<T>& cosines );
    utfQuaternion( resDataTypeEnm type,
                    const gslMatrix& trans );
    utfQuaternion( const gslVector& xAxis,
                    const gslVector& yAxis );
    utfQuaternion( const gslVector& xAxis,
                    const gslVector& yAxis,
                    const gslVector& zAxis );
    // constructors taking euler angles
    utfQuaternion( T rot1, T rot2, T rot3 );

    cow2DArray<T> cosines() const;
    void cosines( T cosines[3][3] ) const;

    virtual utfEngineeringData<T>* Copy() const;

    static int numComponents( resDataTypeEnm type );

    //
    utfQuaternion<T> inverse() const;
    utfQuaternion<T> mult( const utfQuaternion<T>& q) const;
    utfVector<T> toVector() const;

    // local directions of surface in space
    // 3-axis of plane returned; 1 & 2 according to *this quat
    bool projectOn( const utfQuaternion<T>& plane,
                    unsigned int twoAxisIndex=1,
                    double projectionTolCosine=0.866 );

    ~utfQuaternion();

    void Print(aioostream&, int=0) const;
    // rotation matrix for 3D qauternion
    inline T R11() const; // x-axis
    inline T R12() const;
    inline T R13() const;

    inline T R21() const; // y-axis
    inline T R22() const;
    inline T R23() const;

    inline T R31() const; // z-axis
    inline T R32() const;
    inline T R33() const;

    // rotation matrix for 2D qauternion
    inline T R11_2d() const;
    inline T R12_2d() const;
    inline T R21_2d() const;
    inline T R22_2d() const;
    inline T R33_2d() const;

protected:
    utfQuaternion( resDataTypeEnm type);

private:
    cow2DArray<T> quatToCosine3D() const;
    cow2DArray<T> quatToCosine2D() const;
};



template <class T>
inline T
utfQuaternion<T>::R11() const
{
    return utfQuat3dBase<T>( utfEngineeringData<T>::Data ).R11();
}

template <class T>
inline T
utfQuaternion<T>::R12() const
{ 
    return utfQuat3dBase<T>( utfEngineeringData<T>::Data ).R12();
}

template <class T>
inline T
utfQuaternion<T>::R13() const
{ 
    return utfQuat3dBase<T>( utfEngineeringData<T>::Data ).R13();
}

template <class T>
inline T
utfQuaternion<T>::R21() const
{ 
    return utfQuat3dBase<T>( utfEngineeringData<T>::Data ).R21();
}

template <class T>
inline T
utfQuaternion<T>::R22() const
{ 
    return utfQuat3dBase<T>( utfEngineeringData<T>::Data ).R22();
}

template <class T>
inline T
utfQuaternion<T>::R23() const
{ 
    return utfQuat3dBase<T>( utfEngineeringData<T>::Data ).R23();
}

template <class T>
inline T
utfQuaternion<T>::R31() const
{ 
    return utfQuat3dBase<T>( utfEngineeringData<T>::Data ).R31();
}

template <class T>
inline T
utfQuaternion<T>::R32() const
{ 
    return utfQuat3dBase<T>( utfEngineeringData<T>::Data ).R32();
}

template <class T>
inline T
utfQuaternion<T>::R33() const
{ 
    return utfQuat3dBase<T>( utfEngineeringData<T>::Data ).R33();
}

////////////////

template <class T>
inline T
utfQuaternion<T>::R11_2d() const
{ 
    return utfQuat2dBase<T>( utfEngineeringData<T>::Data ).R11_2d();
}

template <class T>
inline T
utfQuaternion<T>::R12_2d() const
{ 
    return utfQuat2dBase<T>( utfEngineeringData<T>::Data ).R12_2d();
}

template <class T>
inline T
utfQuaternion<T>::R21_2d() const
{ 
    return utfQuat2dBase<T>( utfEngineeringData<T>::Data ).R21_2d();
}

template <class T>
inline T
utfQuaternion<T>::R22_2d() const
{ 
    return utfQuat2dBase<T>( utfEngineeringData<T>::Data ).R22_2d();
}

template <class T>
inline T
utfQuaternion<T>::R33_2d() const
{ 
    return utfQuat2dBase<T>( utfEngineeringData<T>::Data ).R33_2d();
}


#endif // utfQuaternion_h
