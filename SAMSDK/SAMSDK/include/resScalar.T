#ifndef resScalar_T
#define resScalar_T

#include <clsClassRegistrar.h>
#include <clsExtQuant.h>

#include <nexAssertException.h>

#include <mdlFlatArray.h>
#include <resCIPFlatArray.h>

#include <resScalar.h>

template <class T>
resScalar<T>::resScalar(const resFieldDescriptionShortcut& description)
    :   resField(description)
{
    if (ConstFieldDescription().DataType() != res_SCALAR)
        FieldDescription().SetType(res_SCALAR);

    SetInitialize();
}

template <class T>
resScalar<T>::resScalar(const resFieldDescriptionShortcut& description, resHolder<T> _fieldData)
    :   resField(description),
        fieldData(_fieldData)
{
    if (ConstFieldDescription().DataType() != res_SCALAR)
        FieldDescription().SetType(res_SCALAR);

    SetInitialize();
}

template <class T>
resScalar<T>::resScalar(resFieldDescription* description)
    :   resField(description)
{
    if (ConstFieldDescription().DataType() != res_SCALAR)
        FieldDescription().SetType(res_SCALAR);

    SetInitialize();
}

template <class T>
resScalar<T>::resScalar(resFieldDescription* description, resHolder<T> _fieldData)
    :   resField(description),
        fieldData(_fieldData)
{
    if (ConstFieldDescription().DataType() != res_SCALAR)
        FieldDescription().SetType(res_SCALAR);

    SetInitialize();
}

template <class T>
resScalar<T>::resScalar()
    :   resField()
{
    SetInitialize();
}

template <class T>
resScalar<T>::resScalar(const resScalar<T>& copy)
    :   resField(copy),
        fieldData(copy.fieldData),
        m_ClsUid(copy.m_ClsUid)
{
    SetInitialize();
}

template <class T>
resScalar<T>::~resScalar()
{
    // do nothing
}

template <class T>
resScalar<T>& resScalar<T>::operator=(const resScalar<T>& copy)
{
    if (this != &copy)
    {
        resField::BaseFieldCopy(copy);
        fieldData = copy.fieldData;
        m_ClsUid = copy.m_ClsUid;
        SetInitialize();
    }
    return *this;
}

template <class T>
void resScalar<T>::Allocate()
{
    ConstFieldDescription().AllocatePrin(fieldData);
}

template <class T>
resField* resScalar<T>::Copy() const
{
    return new resScalar<T>(*this);
}

// Math operators
template <class T>
void resScalar<T>::ScalarAdd(const resScalar<T>& lhs, const T rhs)
{
    // todo
}

template <class T>
resScalar<T>* resScalar<T>::operator+(const resScalar<T>& rhs) const
{
    // todo
    return 0;
}

template <class T>
void resScalar<T>::ScalarSub(const resScalar<T>& lhs, const T rhs)
{
    // todo
}

template <class T>
resScalar<T>* resScalar<T>::operator-(const resScalar<T>& rhs) const
{
    // todo
    return 0;
}

template <class T>
void resScalar<T>::ScalarMult(const resScalar<T>& lhs, const T rhs)
{
    // todo
}

template <class T>
resScalar<T>* resScalar<T>:: operator*(const resScalar<T>& rhs) const
{
    // todo
    return 0;
}

template <class T>
void resScalar<T>::ScalarDiv(const resScalar<T>& lhs, const T rhs)
{
    // todo
}

template <class T>
resScalar<T>* resScalar<T>::operator/(const resScalar<T>& rhs) const
{
    // todo
    return 0;
}

template <class T>
resField* resScalar<T>::UnaryNegative() const
{
    // todo
    return 0;
}

template <class T>
resField* resScalar<T>::opPower(float exponent) const
{
    // todo
    return 0;
}

template <class T>
resField* resScalar<T>::opAbs() const
{
    // todo
    return 0;
}

template <class T>
resField* resScalar<T>::opAmplitude() const
{
    // todo
    return 0;
}

template <class T>
resField* resScalar<T>::opPhase() const
{
    // todo
    return 0;
}

template <class T>
resField* resScalar<T>::opReal() const
{
    // todo
    return 0;
}

template <class T>
resField* resScalar<T>::opImag() const
{
    // todo
    return 0;
}

template <class T>
resField* resScalar<T>::UnaryOperation(T(*fPtr) (T), QString) const
{
    // todo
    return 0;
}

template <class T>
resField* resScalar<T>::ComplexAtPhase(float phaseAngle) const
{
    // todo
    return 0;
}

// Database interface
template <class T>
void* resScalar<T>::Ctor(clsReadVisitor& rv)
{
    return new resScalar<T>(rv);
}

template <class T>
resScalar<T>::resScalar(const clsReadVisitor& rv)
    :   resField(CLS_READ_BASE(rv)),
        fieldData(CLS_READ_CIPFlatArray(rv, T, fieldData)),
        m_ClsUid(rv.GetUid())
{
    SetInitialize();
}

template <class T>
void resScalar<T>::DBWrite(const clsWriteVisitor& wv) const
{
    CLS_WRITE_CHECK(wv);
    CLS_WRITE_BASE(wv, resField);
    CLS_WRITE_CIPFlatArray(wv, T, fieldData, fieldData);
}

template <class T>
void resScalar<T>::InitializeMetadata(clsClassRegistrar& reg)
{
    reg.CreateClassMD(typArchCompTable::GetName(TypeId()), TypeId(), 203, resScalar<T>::Ctor, resField::TypeId())
        .CLS_ATTR_CIPFlatArray(fieldData)
        .AddDtor(resField::CowDtor)
        .AddTableExtentQuantum(clsExtQuant::Instance().ExtentQuantumConstSmall());
}

template <class T>
void resScalar<T>::SetGlobalToLocalQuat(const resQuaternion<T>* quat)
{
    nexAssertException exc(QT_TR_NOOP_UTF8("!\"NA\""));
    SAM_THROW(exc);
}

#endif // #ifndef resScalar_T
     
