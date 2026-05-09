#ifndef resTensor_T
#define resTensor_T

#include <qmath.h>

#include <clsClassRegistrar.h>
#include <clsExtQuant.h>

#include <resCIPFlatArray.h>
#include <resQuaternion.h>
#include <resTensor.h>


template <class T>
resTensor<T>::~resTensor()
{
	// do nothing
}

template <class T>
const resQuaternion<T>& resTensor<T>::ConstPrinToGlobalQuat() const
{
    return prinToGlobalQuat.ConstGet();
}

template <class T>
const resQuaternion<T>& resTensor<T>::ConstGlobalToLocalQuat() const
{
    return globalToLocalQuat.ConstGet();
}

template <class T>
void resTensor<T>::SetAsPrincipal(bool asPrin)
{
    asPrincipal = asPrin;

    if (ConstFieldDescription().DataType() > res_TENSOR_2D_SURFACE)
        assert(0); // todo, odiCUtils::Assert(0);
    else if (asPrincipal)
        FieldDescription().SetAsPrincipalValues();
    else
        FieldDescription().SetAsComponents();
}

template <class T>
T resTensor<T>::ComplexFromRealImaginary(
    resComplexDisplayEnm complexDisplay,
    float phaseAngle,
    T Re,
    T Im
) const
{
    if (complexDisplay == res_IMAGINARY)
    {
        return Im;
    }
    else if (complexDisplay == res_COMPLEX_MAGNITUDE)
    {
        return sqrt(Re * Re + Im * Im);
    }
    else if (complexDisplay == res_COMPLEX_PHASE)
    {
        if (Re != 0.0 || Im != 0.0)
            return atan(Im / Re);
        else
            return 0.0;
    }
    else if (complexDisplay == res_COMPLEX_VAL_AT_ANGLE)
    {
        return cos(phaseAngle) * Re - sin(phaseAngle) * Im;
    }
    else
    {
        return Re;
    }
}

template <class T>
resQuaternion<T>& resTensor<T>::PrinToGlobalQuat()
{
    return prinToGlobalQuat.Get();
}

template <class T>
resQuaternion<T>& resTensor<T>::GlobalToLocalQuat()
{
    return globalToLocalQuat.Get();
}

template <class T>
void resTensor<T>::SetPrinToGlobalQuat(resQuaternion<T>* quat)
{
    prinToGlobalQuat = quat;
}

template <class T>
void resTensor<T>::SetPrinToGlobalQuat(const resQuaternion<T>& quat)
{
    prinToGlobalQuat = quat;
}

template <class T>
void resTensor<T>::SetTensor(resHolder<T> _fieldData)
{
    fieldData = _fieldData;
}

template <class T>
resField* resTensor<T>::Copy() const
{
    return 0;
}

template <class T>
void resTensor<T>::SetOrientation(const resField& orientation)
{
    // todo
}

template <class T>
void* resTensor<T>::Ctor(clsReadVisitor& rv)
{
    return 0;
}

template <class T>
resTensor<T>::resTensor(const clsReadVisitor& rv)
    :   resField(CLS_READ_BASE(rv)),
        numPrinValues(CLS_READ_PRIM(rv, int, numPrinValues)),
        numCompValues(CLS_READ_PRIM(rv, int, numCompValues)),
        order(CLS_READ_PRIM(rv, int, order)),
        frame(CLS_READ_OBJ(rv, frame)),
        fieldData(CLS_READ_CIPFlatArray(rv, T, fieldData)),
        globalToLocalQuat(0),
        prinToGlobalQuat(0),
        asPrincipal(CLS_READ_PRIM(rv, bool, asPrincipal)),
        m_ClsUid(rv.GetUid())
{
    if (asPrincipal)
    {
        if (rv.FieldIsPresent("prinToGlobalQuat#OID"))
        {
            prinToGlobalQuat = CLS_READ_COW(rv, quatCOW, resQuaternion<T>, prinToGlobalQuat);
        }
        else
        {
            // todo
        }
    }
    SetInitialize();
}

template <class T>
void resTensor<T>::DBWrite(const clsWriteVisitor& wv) const
{
    CLS_WRITE_CHECK(wv);
    CLS_WRITE_BASE(wv, resField);
    CLS_WRITE_PRIM(wv, numPrinValues);
    CLS_WRITE_PRIM(wv, numCompValues);
    CLS_WRITE_PRIM(wv, order);
    CLS_WRITE_OBJ(wv, frame, frame);
    CLS_WRITE_CIPFlatArray(wv, T, fieldData, fieldData);
    CLS_WRITE_PRIM(wv, asPrincipal);
    if (asPrincipal)
        CLS_WRITE_CIPFlatArray(wv, T, quatData, prinToGlobalQuat.ConstGet().ConstQuaternion());
}

template <class T>
void resTensor<T>::InitializeMetadata(clsClassRegistrar& reg)
{
    reg.CreateClassMD(typArchCompTable::GetName(TypeId()), TypeId(), 203, resTensor<T>::Ctor, resField::TypeId())
        .CLS_ATTR_INT(numPrinValues)
        .CLS_ATTR_INT(numCompValues)
        .CLS_ATTR_INT(order)
        .CLS_ATTR_OBJ(frame, resFieldFrameShortcut)
        .CLS_ATTR_CIPFlatArray(fieldData)
        .CLS_ATTR_BOOL(asPrincipal)
        .CLS_ATTR_CIPFlatArray(quatData)
        .AddDtor(resField::CowDtor)
        .AddTableExtentQuantum(clsExtQuant::Instance().ExtentQuantumConstSmall());
}

template <class T>
resField* resTensor<T>::GetTransformed(const resDatumOrientation& cSys) const
{
    // todo
    return 0;
}

template <class T>
resTensor<T>::resTensor(
    const resFieldDescriptionShortcut& desc,
    resHolder<T> _fieldData,
    int _numPrinValues,
    int _numCompValues,
    int _order,
    bool _asPrincipal
)
    :   resField(desc),
        numPrinValues(_numPrinValues),
        numCompValues(_numCompValues),
        order(_order),
        fieldData(_fieldData),
        globalToLocalQuat(0),
        prinToGlobalQuat(0),
        asPrincipal(_asPrincipal)
{
    SetInitialize();
}

template <class T>
resTensor<T>::resTensor(
    const resFieldDescriptionShortcut& desc,
    int _numPrinValues,
    int _numCompValues,
    int _order,
    bool _asPrincipal
)
    :   resField(desc),
        numPrinValues(_numPrinValues),
        numCompValues(_numCompValues),
        order(_order),
        globalToLocalQuat(0),
        prinToGlobalQuat(0),
        asPrincipal(_asPrincipal)
{
    SetInitialize();
}

template <class T>
resTensor<T>::resTensor(
    resFieldDescription* desc,
    resHolder<T> _fieldData,
    int _numPrinValues,
    int _numCompValues,
    int _order,
    bool _asPrincipal
)
    :   resField(desc),
        numPrinValues(_numPrinValues),
        numCompValues(_numCompValues),
        order(_order),
        fieldData(_fieldData),
        globalToLocalQuat(0),
        prinToGlobalQuat(0),
        asPrincipal(_asPrincipal)
{
    SetInitialize();
}

template <class T>
resTensor<T>::resTensor(
    resFieldDescription* desc,
    int _numPrinValues,
    int _numCompValues,
    int _order,
    bool _asPrincipal
)
    :   resField(desc),
        numPrinValues(_numPrinValues),
        numCompValues(_numCompValues),
        order(_order),
        globalToLocalQuat(0),
        prinToGlobalQuat(0),
        asPrincipal(_asPrincipal)
{
    SetInitialize();
}

template <class T>
resTensor<T>::resTensor()
    :   resField(),
        numPrinValues(0),
        numCompValues(0),
        order(0),
        globalToLocalQuat(0),
        prinToGlobalQuat(0),
        asPrincipal(true)
{
    SetInitialize();
}

template <class T>
resTensor<T>::resTensor(const resTensor<T>& copy)
    :   resField(copy),
        numPrinValues(copy.numPrinValues),
        numCompValues(copy.numCompValues),
        order(copy.order),
        frame(copy.frame),
        fieldData(copy.fieldData),
        globalToLocalQuat(copy.globalToLocalQuat),
        prinToGlobalQuat(copy.prinToGlobalQuat),
        asPrincipal(copy.asPrincipal),
        m_ClsUid(copy.m_ClsUid)
{
    SetInitialize();
}

template <class T>
void resTensor<T>::BaseTensorCopy(const resTensor<T>& copy)
{
    BaseFieldCopy(copy);
    numPrinValues = copy.numPrinValues;
    numCompValues = copy.numCompValues;
    order = copy.order;
    fieldData = copy.fieldData;
    globalToLocalQuat = copy.globalToLocalQuat;
    prinToGlobalQuat = copy.prinToGlobalQuat;
    SetInitialize();
    asPrincipal = copy.asPrincipal;
}

template <class T>
resHolder<T> resTensor<T>::Tensor()
{
    return fieldData;
}

#endif