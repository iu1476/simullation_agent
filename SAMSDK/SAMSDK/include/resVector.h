#ifndef resVector_h
#define resVector_h

// Begin local includes
#include <resField.h>
#include <resHolder.h>
#include <resQuaternion.h>
#include <resFieldFrameShortcut.h>
#include <typTypeTag.h>

#include <clsUid.h>

// Forward declarations
template <class T> class resScalar;
template <class T> class resQuaternion2d;
template <class T> class resQuaternion3d;
template <class T> class resMatrix;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;
class resDatumOrientation;

template <class T>
class resVector : public resField
{
    typedef cowCOW< resQuaternion<T>, cowVirtual< resQuaternion<T> > > quatCOW;

public:
    resVector(const resFieldDescriptionShortcut& description);
    resVector(const resFieldDescriptionShortcut& description,
        resHolder<T> vectorData);

    resVector(resFieldDescription* description);
    resVector(resFieldDescription* description,
        resHolder<T> vectorData);

    resVector();
    resVector(const resVector<T>& copy);

    resVector* DeepCopy();

    ~resVector();

    resVector<T>& operator=(const resVector<T>& rhs);

    void Allocate();

    void SetInitialize(T initValue) { initialize = initValue; }
    T Initialize() const { return initialize; }

    int Width() const { return ConstFieldDescription().Width(); }
    int Length() const { return ConstFieldDescription().Length(); }

    resQuaternion3d<T>* ToQuaternion(const resFieldDescription& desc) const;
    resQuaternion2d<T>* ToQuaternion2d(const resFieldDescription& desc) const;

    resField* ToMatrix(int rows, int cols) const;

    resScalar<T>* Magnitude() const;

    resScalar<T>* Comp(const QString& compLabel) const;

    void SetVector(resHolder<T> fieldData);

    inline T& Get(int dataIndex, int compIndex);

    inline T* Get(int dataIndex);

    inline T ConstGet(int dataIndex, int compIndex) const;

    inline const T* ConstGet(int dataIndex) const;

    inline T& Get2(int dataIndex, int compIndex);

    inline T* Get2(int dataIndex);

    inline T ConstGet2(int dataIndex, int compIndex) const;

    inline const T* ConstGet2(int dataIndex) const;

    const resQuaternion<T>& ConstGlobalToLocalQuat() const;
    resQuaternion<T>& GlobalToLocalQuat();
    void SetGlobalToLocalQuat(const resQuaternion<T>& quat);
    void SetGlobalToLocalQuat(resQuaternion<T>* quat);

    void SetFrame(const resFieldFrameShortcut& fr) { frame = fr; }

    virtual resField* Copy() const;
    virtual void SetOrientation(const resField& orientation);

    void ScalarAdd(const resVector<T>& lhs,
        const T rhs);

    resVector<T>* operator+(const resVector<T>& rhs) const;

    void ScalarSub(const resVector<T>& lhs,
        const T rhs);

    resVector<T>* operator-(const resVector<T>& rhs) const;

    void ScalarMult(const resVector<T>& lhs,
        const T rhs);

    void ScalarDiv(const resVector<T>& lhs,
        const T rhs);

    resField* opPower(float exponent) const;
    resField* opAbs() const;
    resField* opAmplitude() const;
    resField* opPhase() const;
    resField* opReal() const;
    resField* opImag() const;
    resField* UnaryNegative() const;
    resField* UnaryOperation(T(*opPtr) (T), QString opLabel) const;

    resField* ComplexAtPhase(float phaseAngle) const;

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    // Database interface
    static void* Ctor(clsReadVisitor& rv);
    resVector(const clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

    inline const resHolder<T>& ConstVector() const;

    virtual resField* GetTransformed(const resDatumOrientation& cSys) const;

private:
    inline resHolder<T> Vector();

    resHolder<T> fieldData; // 80
    quatCOW globalToLocalQuat; // 96
    resFieldFrameShortcut frame; // 112
    T initialize; // 144

    void SetInitialize();

    resScalar<T>* Comp(resComponentEnm comp, resFieldDescription* desc) const;

    clsUid m_ClsUid; // 152
};

//
// SECTION: Inlines
//

template <class T>
inline T&
resVector<T>::Get(int dataIndex, int compIndex)
{
    return fieldData.Get(dataIndex, compIndex);
}

template <class T>
inline T*
resVector<T>::Get(int dataIndex)
{
    return fieldData.Get(dataIndex);
}

template <class T>
inline T
resVector<T>::ConstGet(int dataIndex, int compIndex) const
{
    return fieldData.ConstGet(dataIndex, compIndex);
}

template <class T>
inline const T*
resVector<T>::ConstGet(int dataIndex) const
{
    return fieldData.ConstGet(dataIndex);
}

template <class T>
inline T&
resVector<T>::Get2(int dataIndex, int compIndex)
{
    return fieldData.Get(dataIndex + ConstFieldDescription().Length(), compIndex);
}

template <class T>
inline T*
resVector<T>::Get2(int dataIndex)
{
    return fieldData.Get(ConstFieldDescription().Length() + dataIndex);
}

template <class T>
inline T
resVector<T>::ConstGet2(int dataIndex, int compIndex) const
{
    return fieldData.ConstGet(dataIndex + ConstFieldDescription().Length(), compIndex);
}

template <class T>
inline const T*
resVector<T>::ConstGet2(int dataIndex) const
{
    return fieldData.ConstGet(dataIndex + ConstFieldDescription().Length());
}

template <class T>
inline resHolder<T>
resVector<T>::Vector()
{
    return fieldData;
}

template <class T>
inline const resHolder<T>&
resVector<T>::ConstVector() const
{
    return fieldData;
}

#define RESVECTOR_DECL(TYPE,NAME)\
typedef resVector<TYPE> NAME;

#endif // #ifndef resVector_h