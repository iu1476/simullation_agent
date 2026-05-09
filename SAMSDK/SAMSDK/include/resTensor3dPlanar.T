#ifndef resTensor3dPlanar_T
#define resTensor3dPlanar_T

#include <resTensor3dPlanar.h>
#include <resTypeTable.h>

#include <resTensor.T>

template <class T>
resTensor3dPlanar<T>::resTensor3dPlanar(const resFieldDescriptionShortcut& fieldDesc)
    :   resTensor<T>(fieldDesc, 3, 4, 2, true)
{
    // todo, global quaternion
}

template <class T>
resTensor3dPlanar<T>::resTensor3dPlanar(
    const resFieldDescriptionShortcut& fieldDesc,
    resHolder<T> fieldData,
    resHolder<T> quatData
)
    :   resTensor<T>(fieldDesc, fieldData, 3, 4, 2, true)
{
    // todo, global quaternion
}

template <class T>
resTensor3dPlanar<T>::resTensor3dPlanar(
    const resFieldDescriptionShortcut& fieldDesc,
    resHolder<T> fieldData
)
    :   resTensor<T>(fieldDesc, fieldData, 3, 4, 2, false)
{
    // do nothing
}

template <class T>
resTensor3dPlanar<T>::resTensor3dPlanar(resFieldDescription* fieldDesc)
    :   resTensor<T>(fieldDesc, 3, 4, 2, fieldDesc->AsPrincipal())
{
    if (fieldDesc->AsPrincipal())
    {
        // todo
    }
}

template <class T>
resTensor3dPlanar<T>::resTensor3dPlanar(
    resFieldDescription* fieldDesc,
    resHolder<T> fieldData,
    resHolder<T> quatData
)
    :   resTensor<T>(fieldDesc, fieldData, 3, 4, 2, true)
{
    // todo, global quaternion
}
template <class T>
resTensor3dPlanar<T>::resTensor3dPlanar(
    resFieldDescription* fieldDesc,
    resHolder<T> fieldData
)
    :   resTensor<T>(fieldDesc, fieldData, 3, 4, 2, false)
{
    // do nothing
}
template <class T>
resTensor3dPlanar<T>::resTensor3dPlanar()
    :   resTensor<T>()
{
    // do nothing
}

template <class T>
resTensor3dPlanar<T>::~resTensor3dPlanar()
{
    // do nothing
}

template <class T>
resTensor3dPlanar<T>& resTensor3dPlanar<T>::operator=(const resTensor3dPlanar<T>& copy)
{
    if (this != &copy)
        resTensor<T>::BaseTensorCopy(copy);

    return *this;
}

template <class T>
resQuaternion3d<T>& resTensor3dPlanar<T>::PrinToGlobal3dQuat()
{
    // todo
    resQuaternion3d<T> result;
    return result;
}

template <class T>
const resQuaternion3d<T>& resTensor3dPlanar<T>::ConstPrinToGlobal3dQuat() const
{
    // todo
    return 0;
}

template <class T>
resQuaternion3d<T>& resTensor3dPlanar<T>::GlobalToLocal3dQuat()
{
    // todo
    resQuaternion3d<T> result;
    return result;
}

template <class T>
const resQuaternion3d<T>& resTensor3dPlanar<T>::ConstGlobalToLocal3dQuat() const
{
    // todo
    return 0;
}

template <class T>
void resTensor3dPlanar<T>::SetGlobalToLocalQuat(const resQuaternion<T>& quat)
{
    // todo
}

template <class T>
void resTensor3dPlanar<T>::SetGlobalToLocalQuat(resQuaternion<T>* quat)
{
    // todo
}

template <class T>
void resTensor3dPlanar<T>::Allocate()
{
    // todo
}

template <class T>
resScalar<T>* resTensor3dPlanar<T>::MaxPrincipal() const
{
    // todo
    return 0;
}

template <class T>
resScalar<T>* resTensor3dPlanar<T>::MidPrincipal() const
{
    // todo
    return 0;
}

template <class T>
resScalar<T>* resTensor3dPlanar<T>::MinPrincipal() const
{
    // todo
    return 0;
}

template <class T>
resScalar<T>* resTensor3dPlanar<T>::MaxInPlanePrincipal() const
{
    // todo
    return 0;
}

template <class T>
resScalar<T>* resTensor3dPlanar<T>::MinInPlanePrincipal() const
{
    // todo
    return 0;
}

template <class T>
resScalar<T>* resTensor3dPlanar<T>::OutOfPlanePrincipal() const
{
    // todo
    return 0;
}

template <class T>
resScalar<T>* resTensor3dPlanar<T>::Mises() const
{
    // todo
    return 0;
}

template <class T>
resScalar<T>* resTensor3dPlanar<T>::Tresca() const
{
    // todo
    return 0;
}

template <class T>
resScalar<T>* resTensor3dPlanar<T>::Pressure(
    bool needComplexOperation ,
    resComplexDisplayEnm complexDisplay,
    float phaseAngle
) const
{
    // todo
    return 0;
}

template <class T>
resScalar<T>* resTensor3dPlanar<T>::Inv3() const
{
    // todo
    return 0;
}

template <class T>
resScalar<T>* resTensor3dPlanar<T>::Comp(const QString& compLabel) const
{
    // todo
    return 0;
}

template <class T>
resTensor<T>* resTensor3dPlanar<T>::ComputePrincipalValues() const
{
    // todo
    return 0;
}

template <class T>
resTensor<T>* resTensor3dPlanar<T>::ComputeComponents() const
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
resField* resTensor3dPlanar<T>::Copy() const
{
    return new resTensor3dPlanar<T>(*this);
}

template <class T>
void* resTensor3dPlanar<T>::Ctor(clsReadVisitor& rv)
{
    return new resTensor3dPlanar<T>(rv);
}

template <class T>
resTensor3dPlanar<T>::resTensor3dPlanar(const clsReadVisitor& rv)
{
    // TODO
}

template <class T>
void resTensor3dPlanar<T>::DBWrite(const clsWriteVisitor& wv) const
{
    // TODO
}

template <class T>
void resTensor3dPlanar<T>::InitializeMetadata(clsClassRegistrar& reg)
{
    // TODO
}

template <class T>
resTensor<T>* resTensor3dPlanar<T>::operator+(const resTensor<T>& rhs) const
{
    // TODO
    return 0;
}

template <class T>
resTensor<T>* resTensor3dPlanar<T>::operator-(const resTensor<T>& rhs) const
{
    // TODO
    return 0;
}

template <class T>
resTensor<T>* resTensor3dPlanar<T>::operator/(const resScalar<T>& rhs) const
{
    // TODO
    return 0;
}

template <class T>
resTensor<T>* resTensor3dPlanar<T>::operator+(const T rhs) const
{
    // TODO
    return 0;
}

template <class T>
resTensor<T>* resTensor3dPlanar<T>::operator-(const T rhs) const
{
    // TODO
    return 0;
}

template <class T>
resTensor<T>* resTensor3dPlanar<T>::operator*(const T rhs) const
{
    // TODO
    return 0;
}

template <class T>
resTensor<T>* resTensor3dPlanar<T>::operator/(const T rhs) const
{
    // TODO
    return 0;
}

template <class T>
void resTensor3dPlanar<T>::ScalarAdd(const resTensor<T>& lhs,
    const T rhs,
    const bool gToLTransfer)
{
    // todo
}

template <class T>
void resTensor3dPlanar<T>::ScalarSub(const resTensor<T>& lhs,
    const T rhs,
    const bool gToLTransfer)
{
    // todo
}

template <class T>
void resTensor3dPlanar<T>::ScalarMult(const resTensor<T>& lhs,
    const T rhs,
    const bool gToLTransfer)
{
    // todo
}

template <class T>
void resTensor3dPlanar<T>::ScalarDiv(
    const resTensor<T>& lhs,
    const T rhs,
    const bool gToLTransfer
)
{
    // todo
}

template <class T>
resField* resTensor3dPlanar<T>::opPower(float exponent) const
{
    // todo
    return 0;
}

template <class T>
resField* resTensor3dPlanar<T>::UnaryNegative() const
{
    // todo
    return 0;
}

template <class T>
resField* resTensor3dPlanar<T>::opAbs() const
{
    // todo
    return 0;
}

template <class T>
resField* resTensor3dPlanar<T>::opAmplitude() const
{
    // todo
    return 0;
}

template <class T>
resField* resTensor3dPlanar<T>::opPhase() const
{
    // todo
    return 0;
}

template <class T>
resField* resTensor3dPlanar<T>::opReal() const
{
    // todo
    return 0;
}

template <class T>
resField* resTensor3dPlanar<T>::opImag() const
{
    // todo
    return 0;
}

template <class T>
resField* resTensor3dPlanar<T>::UnaryOperation(T(*fPtr) (T), QString opLabel) const
{
    // todo
    return 0;
}

template <class T>
resField* resTensor3dPlanar<T>::ComplexAtPhase(float phaseAngle) const
{
    // todo
    return 0;
}
template <class T>
resScalar<T>* resTensor3dPlanar<T>::Comp(resComponentEnm comp, resFieldDescription* fieldDesc) const
{
    // TODO
    return 0;
}

template <class T>
void resTensor3dPlanar<T>::CopyOrientation(
    resQuaternion3d<T>& res,
    const resQuaternion<T>& arg,
    bool partial
) const
{

}

#endif