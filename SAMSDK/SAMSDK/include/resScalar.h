#ifndef resScalar_h
#define resScalar_h

// Begin local includes
#include <resField.h> 
#include <resHolder.h>
#include <typTypeTag.h>
#include <clsUid.h>

// Forward declarations
class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;
template <class P>
class resQuaternion;

template <class T>
class resScalar : public resField
{
public:
    resScalar(const resFieldDescriptionShortcut& description);
    resScalar(const resFieldDescriptionShortcut& description, resHolder<T> fieldData);

    resScalar(resFieldDescription* description);
    resScalar(resFieldDescription* description, resHolder<T> fieldData);

    resScalar();
    resScalar(const resScalar<T>& copy);

    ~resScalar();

    resScalar<T>& operator=(const resScalar<T>&);

    void Allocate();

    void SetInitialize(T initValue) { initialize = initValue; }

    inline T& operator[](const int i);
    inline T  operator[](const int i) const;
    inline T& Get(const int i);
    inline T& Get2(const int i);
    inline const T* dataPointer() const;
    inline const T* dataPointer2() const;
    inline T  ConstGet(const int i) const;
    inline T  ConstGet2(const int i) const;
    inline void SetScalar(resHolder<T> fieldData);
    inline const resHolder<T>& ConstScalar() const;

    virtual resField* Copy() const;

    // Math operators
    void ScalarAdd(const resScalar<T>& lhs, const T rhs);

    resScalar<T>* operator+(const resScalar<T>& rhs) const;

    void ScalarSub(const resScalar<T>& lhs, const T rhs);

    resScalar<T>* operator-(const resScalar<T>& rhs) const;

    void ScalarMult(const resScalar<T>& lhs, const T rhs);

    resScalar<T>* operator*(const resScalar<T>& rhs) const;

    void ScalarDiv(const resScalar<T>& lhs, const T rhs);

    resScalar<T>* operator/(const resScalar<T>& rhs) const;

    resField* UnaryNegative() const;
    resField* opPower(float exponent) const;
    resField* opAbs() const;
    resField* opAmplitude() const;
    resField* opPhase() const;
    resField* opReal() const;
    resField* opImag() const;
    resField* UnaryOperation(T(*fPtr) (T), QString) const;

    resField* ComplexAtPhase(float phaseAngle) const;

    // For dynamic casting only
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    // Database interface
    static void* Ctor(clsReadVisitor& rv);
    resScalar(const clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

    // for use in templates
    void SetGlobalToLocalQuat(const resQuaternion<T>* quat);

private:
    inline resHolder<T>  Scalar();

    resHolder<T> fieldData; // 80

    T initialize; // 96

    void SetInitialize();

    clsUid m_ClsUid; // 104
};

template <class T>
inline T& resScalar<T>::operator[](const int i)
{
    return fieldData.Get(i, 0);
}

template <class T>
inline T resScalar<T>::operator[](const int i) const
{
    return fieldData.ConstGet(i, 0);
}

template <class T>
inline T& resScalar<T>::Get(const int i)
{
    return fieldData.Get(i, 0);
}

template <class T> inline T& resScalar<T>::Get2(const int i)
{
    return fieldData.Get(i + ConstFieldDescription().Length(), 0);
}

template <class T>
inline const T* resScalar<T>::dataPointer() const
{
    return fieldData.ConstGet(0);
}

template <class T>
inline const T* resScalar<T>::dataPointer2() const
{
    return fieldData.ConstGet(ConstFieldDescription().Length());
}

template <class T>
inline T resScalar<T>::ConstGet(const int i) const
{
    return fieldData.ConstGet(i, 0);
}

template <class T>
inline T resScalar<T>::ConstGet2(const int i) const
{
    return fieldData.ConstGet(i + ConstFieldDescription().Length(), 0);
}

template <class T>
inline void resScalar<T>::SetScalar(resHolder<T> data)
{
    fieldData = data;
}

template <class T>
inline resHolder<T> resScalar<T>::Scalar()
{
    return fieldData;
}

template <class T>
inline const resHolder<T>& resScalar<T>::ConstScalar() const
{
    return fieldData;
}

#define RESSCALAR_DECL(TYPE, NAME)\
typedef resScalar<TYPE> NAME;

#endif // #ifndef resScalar_h