#ifndef UTFVECTOR_H
#define UTFVECTOR_H

// Begin local includes
#include <utfEngineeringData.h>
// End local includes


// Forward declarations
template <class T>
class utfQuaternion;
template <class T>
class utfQuat2dBase;
template <class T>
class utfQuat3dBase;
class aio_ostream;

template <class T>
class utfVector: public utfEngineeringData<T>
{

public:
    utfVector( const cowList<T>& data);
    utfVector( const T* data, int numData );
    utfVector( T* data, int numData ); // inplace; does not adopt data
    utfVector( const T* data );  // 3D
    utfVector( T data[3] );  // 3D

    // invariant
    T magnitude() const;

    void transform( const utfQuaternion<T>& vec );

    void transform( const utfQuat2dBase<T>& lcs );
    void transform( const utfQuat3dBase<T>& lcs );

    virtual utfEngineeringData<T>* Copy() const;

    ~utfVector();

    void Print(aio_ostream&, int=0) const;

private:

};

#endif // UTFVECTOR_H
