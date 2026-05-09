#ifndef resTensor3dFull_T
#define resTensor3dFull_T

#include <nexDynamicCast.h>

#include <resQuaternion3d.h>
#include <resTensor3dFull.h>
#include <resTypeTable.h>

#include <resTensor.T>

template <class T>
resTensor3dFull<T>::resTensor3dFull(const resFieldDescriptionShortcut& fieldDesc)
    :   resTensor<T>::resTensor(fieldDesc, 3, 6, 3, true)
{
    // todo
}

template <class T>
resTensor3dFull<T>::resTensor3dFull(
    const resFieldDescriptionShortcut& fieldDesc,
    resHolder<T> fieldData,
    resHolder<T> quatData
)
    :   resTensor<T>::resTensor(fieldDesc, fieldData, 3, 6, 3, true)
{
    // todo
}

template <class T>
resTensor3dFull<T>::resTensor3dFull(
    const resFieldDescriptionShortcut& fieldDesc,
    resHolder<T> fieldData
)
    :   resTensor<T>::resTensor(fieldDesc, fieldData, 3, 6, 3, false)
{
    // todo
}

template <class T>
resTensor3dFull<T>::resTensor3dFull(resFieldDescription* fieldDesc)
    : resTensor<T>::resTensor(fieldDesc, 3, 6, 3, fieldDesc->AsPrincipal())
{
    // todo
}

template <class T>
resTensor3dFull<T>::resTensor3dFull(
    resFieldDescription* fieldDesc,
    resHolder<T> fieldData,
    resHolder<T> quatData
)
    :   resTensor<T>::resTensor(fieldDesc, fieldData, 3, 6, 3, true)
{
    // todo
}

template <class T>
resTensor3dFull<T>::resTensor3dFull(
    resFieldDescription* fieldDesc,
    resHolder<T> fieldData
)
    : resTensor<T>::resTensor(fieldDesc, fieldData, 3, 6, 3, false)
{
    // do nothing
}

template <class T>
resTensor3dFull<T>::resTensor3dFull()
{
    // do nothing
}

template <class T>
resTensor3dFull<T>::~resTensor3dFull()
{
    // do nothing
}

template <class T>
resTensor3dFull<T>& resTensor3dFull<T>::operator=(const resTensor3dFull<T>& copy)
{
    if (this != &copy)
        resTensor<T>::BaseTensorCopy(copy);

    return *this;
}

template <class T>
resQuaternion3d<T>& resTensor3dFull<T>::PrinToGlobal3dQuat()
{
    resQuaternion<T>& quat = resTensor<T>::prinToGlobalQuat.Get();
    return dynamicCastRef(resQuaternion3d<T>, quat);
}

template <class T>
const resQuaternion3d<T>& resTensor3dFull<T>::ConstPrinToGlobal3dQuat() const
{
    const resQuaternion<T>& quat = resTensor<T>::prinToGlobalQuat.ConstGet();
    return dynamicCastRef(resQuaternion3d<T>, quat);
}

template <class T>
resQuaternion3d<T>& resTensor3dFull<T>::GlobalToLocal3dQuat()
{
    resQuaternion<T>& quat = resTensor<T>::globalToLocalQuat.Get();
    return dynamicCastRef(resQuaternion3d<T>, quat);
}

template <class T>
const resQuaternion3d<T>& resTensor3dFull<T>::ConstGlobalToLocal3dQuat() const
{
    const resQuaternion<T>& quat = resTensor<T>::globalToLocalQuat.ConstGet();
    return dynamicCastRef(resQuaternion3d<T>, quat);
}

template <class T>
void resTensor3dFull<T>::SetGlobalToLocalQuat(const resQuaternion<T>& quat)
{
    // todo
}

template <class T>
void resTensor3dFull<T>::SetGlobalToLocalQuat(resQuaternion<T>* quat)
{
    // todo
}

template <class T>
void resTensor3dFull<T>::Allocate()
{
    const resFieldDescription& descr = ConstFieldDescription();
    descr.AllocatePrin(this->fieldData);
    if (AsPrincipal())
        resTensor<T>::prinToGlobalQuat.Get().Allocate();

    if (descr.HasOrientation() && !AsShortcut())
    {
        if (resTensor<T>::globalToLocalQuat.HasValue())
            resTensor<T>::globalToLocalQuat.Get().Allocate();
    }
}

template <class T>
resScalar<T>* resTensor3dFull<T>::MaxPrincipal() const
{
    // todo
    return 0;
}

template <class T>
resScalar<T>* resTensor3dFull<T>::MidPrincipal() const
{
    // todo
    return 0;
}

template <class T>
resScalar<T>* resTensor3dFull<T>::MinPrincipal() const
{
    // todo
    return 0;
}

template <class T>
resScalar<T>* resTensor3dFull<T>::MaxInPlanePrincipal() const
{
    // todo
    return 0;
}

template <class T>
resScalar<T>* resTensor3dFull<T>::MinInPlanePrincipal() const
{
    // todo
    return 0;
}

template <class T>
resScalar<T>* resTensor3dFull<T>::OutOfPlanePrincipal() const
{
    // todo
    return 0;
}

template <class T>
resScalar<T>* resTensor3dFull<T>::Mises() const
{
    // todo
    return 0;
}

template <class T>
resScalar<T>* resTensor3dFull<T>::Tresca() const
{
    // todo
    return 0;
}

template <class T>
resScalar<T>* resTensor3dFull<T>::Pressure(
    bool needComplexOperation,
    resComplexDisplayEnm complexDisplay,
    float phaseAngle
) const
{
    // todo
    return 0;
}

template <class T>
resScalar<T>* resTensor3dFull<T>::Inv3() const
{
    // todo
    return 0;
}

template <class T>
resScalar<T>* resTensor3dFull<T>::Comp(const QString& compLabel) const
{
    // todo
    return 0;
}

template <class T>
resTensor<T>* resTensor3dFull<T>::ComputePrincipalValues() const
{
    // todo
    return 0;
}

template <class T>
resTensor<T>* resTensor3dFull<T>::ComputeComponents() const
{
    /*
    if (asPrincipal)
    {
        // todo
        //initialize
    }
    */
    return 0;
}

template <class T>
resField* resTensor3dFull<T>::Copy() const
{
    return new resTensor3dFull<T>(*this);
}

template <class T>
void* resTensor3dFull<T>::Ctor(clsReadVisitor& rv)
{
    return new resTensor3dFull<T>(rv);
}

template <class T>
resTensor3dFull<T>::resTensor3dFull(const clsReadVisitor& rv)
    :   resTensor<T>(CLS_READ_BASE(rv))
{
    // todo
}

template <class T>
void resTensor3dFull<T>::DBWrite(const clsWriteVisitor& wv) const
{
    // todo
}

template <class T>
void resTensor3dFull<T>::InitializeMetadata(clsClassRegistrar& reg)
{
    // todo
}

template <class T>
resTensor<T>* resTensor3dFull<T>::operator+(const resTensor<T>& rhs) const
{
    // todo
    return 0;
}

template <class T>
resTensor<T>* resTensor3dFull<T>::operator-(const resTensor<T>& rhs) const
{
    // todo
    return 0;
}

template <class T>
resTensor<T>* resTensor3dFull<T>::operator/(const resScalar<T>& rhs) const
{
    // todo
    return 0;
}

template <class T>
resTensor<T>* resTensor3dFull<T>::operator+(const T rhs) const
{
    // TODO
    return 0;
}
template <class T>
resTensor<T>* resTensor3dFull<T>::operator-(const T rhs) const
{
    // TODO
    return 0;
}
template <class T>
resTensor<T>* resTensor3dFull<T>::operator*(const T rhs) const
{
    // TODO
    return 0;
}
template <class T>
resTensor<T>* resTensor3dFull<T>::operator/(const T rhs) const
{
    // TODO
    return 0;
}

template <class T>
void resTensor3dFull<T>::ScalarAdd(
    const resTensor<T>& lhs,
    const T rhs,
    const bool gToLTransfer
)
{
    // todo
}
template <class T>
void resTensor3dFull<T>::ScalarSub(
    const resTensor<T>& lhs,
    const T rhs,
    const bool gToLTransfer
)
{
    // todo
}

template <class T>
void resTensor3dFull<T>::ScalarMult(
    const resTensor<T>& lhs,
    const T rhs,
    const bool gToLTransfer
)
{
    // todo
}
template <class T>
void resTensor3dFull<T>::ScalarDiv(
    const resTensor<T>& lhs,
    const T rhs,
    const bool gToLTransfer
)
{
    // todo
}
template <class T>
resField* resTensor3dFull<T>::opPower(float exponent) const
{
    // todo
    return 0;
}
template <class T>
resField* resTensor3dFull<T>::UnaryNegative() const
{
    // todo
    return 0;
}
template <class T>
resField* resTensor3dFull<T>::opAbs() const
{
    // todo
    return 0;
}
template <class T>
resField* resTensor3dFull<T>::opAmplitude() const
{
    // todo
    return 0;
}
template <class T>
resField* resTensor3dFull<T>::opPhase() const
{
    // todo
    return 0;
}
template <class T>
resField* resTensor3dFull<T>::opReal() const
{
    // todo
    return 0;
}
template <class T>
resField* resTensor3dFull<T>::opImag() const
{
    // todo
    return 0;
}
template <class T>
resField* resTensor3dFull<T>::UnaryOperation(T(*fPtr) (T), QString opLabel) const
{
    // todo
    return 0;
}

template <class T>
resField* resTensor3dFull<T>::ComplexAtPhase(float phaseAngle) const
{
    // todo
    return 0;
}

template <class T>
resScalar<T>* resTensor3dFull<T>::Comp(resComponentEnm comp, resFieldDescription* fieldDesc) const
{
    // TODO
    return 0;
}

#endif