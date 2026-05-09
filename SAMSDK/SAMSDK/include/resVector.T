#ifndef resVector_T
#define resVector_T

#include <clsClassRegistrar.h>
#include <clsExtQuant.h>

#include <nexTextException.h>
#include <nexAssertException.h>

#include <resCIPFlatArray.h>

#include <resVector.h>

template <class T>
void resVector<T>::SetInitialize();

template <class T>
resVector<T>::resVector(const resFieldDescriptionShortcut& description)
    :   resField(description),
        globalToLocalQuat(0)
{
    SetInitialize();
}

template <class T>
resVector<T>::resVector(
    const resFieldDescriptionShortcut& description,
    resHolder<T> vectorData
)
    :   resField(description),
        fieldData(vectorData),
        globalToLocalQuat(0)
{
    SetInitialize();
}

template <class T>
resVector<T>::resVector(resFieldDescription* description)
    :   resField(description),
        globalToLocalQuat(0)
{
    SetInitialize();
}

template <class T>
resVector<T>::resVector(
    resFieldDescription* description,
    resHolder<T> vectorData
)
    :   resField(description),
        fieldData(vectorData),
        globalToLocalQuat(0)
{
    SetInitialize();
}

template <class T>
resVector<T>::resVector()
    :   globalToLocalQuat(0)
{
    SetInitialize();
}

template <class T>
resVector<T>::resVector(const resVector<T>& copy)
    :   resField(copy),
        fieldData(copy.fieldData),
        globalToLocalQuat(copy.globalToLocalQuat),
        frame(copy.frame),
        m_ClsUid(copy.m_ClsUid)
{
    SetInitialize();
}

template <class T>
resVector<T>* resVector<T>::DeepCopy()
{
    resFieldDescription* descr = new resFieldDescription(ConstFieldDescription());
    
    resVector<T>* result = new resVector<T>(descr);
    result->Allocate();

    int dataLen = descr->DataLength();
    
    for (int i = 0; i < dataLen; ++i)
    {
        for (int j = 0; j < descr->Width(); ++j)
            result->Get(i, j) = ConstGet(i, j);
    }

    return result;
}

template <class T>
resVector<T>::~resVector()
{
    // do nothing
}

template <class T>
resVector<T>& resVector<T>::operator=(const resVector<T>& rhs)
{
    if (this != &rhs)
    {
        BaseFieldCopy(rhs);
        fieldData = rhs.fieldData;
        globalToLocalQuat = rhs.globalToLocalQuat;
        frame = rhs.frame;
        m_ClsUid = rhs.m_ClsUid;
        SetInitialize();
    }
    return *this;
}

template <class T>
void resVector<T>::Allocate()
{
    const resFieldDescription& fieldDescr = ConstFieldDescription();
    fieldDescr.Allocate(fieldData);
    if (fieldDescr.HasOrientation() && asShortcut)
    {
        if (globalToLocalQuat.HasValue())
            globalToLocalQuat.Get().Allocate();
    }
}

template <class T>
resQuaternion3d<T>* resVector<T>::ToQuaternion(const resFieldDescription& desc) const
{
    // todo
    return 0;
}

template <class T>
resQuaternion2d<T>* resVector<T>::ToQuaternion2d(const resFieldDescription& desc) const
{
    // todo
    return 0;
}

template <class T>
resField* resVector<T>::ToMatrix(int rows, int cols) const
{
    // todo
    return 0;
}

template <class T>
resScalar<T>* resVector<T>::Magnitude() const
{
    // todo
    return 0;
}

template <class T>
resScalar<T>* resVector<T>::Comp(const QString& compLabel) const
{
    // todo
    return 0;
}

template <class T>
void resVector<T>::SetVector(resHolder<T> fieldData)
{
    // todo
}

template <class T>
const resQuaternion<T>& resVector<T>::ConstGlobalToLocalQuat() const
{
    if (globalToLocalQuat.HasValue())
        return globalToLocalQuat.ConstGet();

    if (asShortcut)
    {
        if (frame.HasValue())
        {
            // todo
            ConstFieldDescription();
        }
        else
        {
            nexTextException exc("Internal error - persistent vector without field frame shortcut.");
            SAM_THROW(exc);
        }
    }
    else
    {
        nexTextException exc("No orientation defined for the vector.");
        SAM_THROW(exc);
    }

    return globalToLocalQuat.ConstGet();
}

template <class T>
resQuaternion<T>& resVector<T>::GlobalToLocalQuat()
{
    return globalToLocalQuat.Get();
}

template <class T>
void resVector<T>::SetGlobalToLocalQuat(const resQuaternion<T>& quat)
{
    // todo
}

template <class T>
void resVector<T>::SetGlobalToLocalQuat(resQuaternion<T>* quat)
{
    // todo
}

template <class T>
resField* resVector<T>::Copy() const
{
    return new resVector<T>(*this);
}

template <class T>
void resVector<T>::SetOrientation(const resField& orientation)
{
    // todo
}

template <class T>
void resVector<T>::ScalarAdd(const resVector<T>& lhs, const T rhs)
{
    // todo
}

template <class T>
resVector<T>* resVector<T>::operator+(const resVector<T>& rhs) const
{
    // todo
    return 0;
}

template <class T>
void resVector<T>::ScalarSub(const resVector<T>& lhs, const T rhs)
{
    // todo
}

template <class T>
resVector<T>* resVector<T>::operator-(const resVector<T>& rhs) const
{
    // todo
    return 0;
}

template <class T>
void resVector<T>::ScalarMult(const resVector<T>& lhs, const T rhs)
{
    // todo
}

template <class T>
void resVector<T>::ScalarDiv(const resVector<T>& lhs, const T rhs)
{
    // todo
}

template <class T>
resField* resVector<T>::opPower(float exponent) const
{
    // todo
    return 0;
}

template <class T>
resField* resVector<T>::opAbs() const
{
    // todo
    return 0;
}

template <class T>
resField* resVector<T>::opAmplitude() const
{
    // todo
    return 0;
}

template <class T>
resField* resVector<T>::opPhase() const
{
    // todo
    return 0;
}

template <class T>
resField* resVector<T>::opReal() const
{
    // todo
    return 0;
}

template <class T>
resField* resVector<T>::opImag() const
{
    // todo
    return 0;
}

template <class T>
resField* resVector<T>::UnaryNegative() const
{
    // todo
    return 0;
}

template <class T>
resField* resVector<T>::UnaryOperation(T(*opPtr) (T), QString opLabel) const
{
    // todo
    return 0;
}

template <class T>
resField* resVector<T>::ComplexAtPhase(float phaseAngle) const
{
    // todo
    return 0;
}

template <class T>
void* resVector<T>::Ctor(clsReadVisitor& rv)
{
    return new resVector<T>(rv);
}

template <class T>
resVector<T>::resVector(const clsReadVisitor& rv)
    :   resField(CLS_READ_BASE(rv)),
        fieldData(CLS_READ_CIPFlatArray(rv, T, fieldData)),
        globalToLocalQuat(0),
        frame(CLS_READ_OBJ(rv, frame)),
        m_ClsUid(rv.GetUid())
{
    SetInitialize();
}

template <class T>
void resVector<T>::DBWrite(const clsWriteVisitor& wv) const
{
    CLS_WRITE_CHECK(wv);
    CLS_WRITE_BASE(wv, resField);
    CLS_WRITE_CIPFlatArray(wv, T, fieldData, fieldData);
    
    if (wv.FieldIsPresent("frame#OID"))
        CLS_WRITE_OBJ(wv, frame, frame);
}

template <class T>
void resVector<T>::InitializeMetadata(clsClassRegistrar& reg)
{
    reg.CreateClassMD(typArchCompTable::GetName(TypeId()), TypeId(), 203, resVector<T>::Ctor, resField::TypeId())
        .CLS_ATTR_CIPFlatArray(fieldData)
        .CLS_ATTR_OBJ(frame, resFieldFrameShortcut)
        .AddDtor(resField::CowDtor)
        .AddTableExtentQuantum(clsExtQuant::Instance().ExtentQuantumConstSmall());
}

template <class T>
resField* resVector<T>::GetTransformed(const resDatumOrientation& cSys) const
{
    // todo
    return 0;
}

template <class T>
resScalar<T>* resVector<T>::Comp(resComponentEnm comp, resFieldDescription* desc) const
{
    // todo
    return 0;
}

#endif