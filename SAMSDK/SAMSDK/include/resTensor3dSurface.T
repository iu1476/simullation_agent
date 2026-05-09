#ifndef resTensor3dSurface_T
#define resTensor3dSurface_T

#include <resTensor3dSurface.h>
#include <resTypeTable.h>

#include <resTensor.T>

template <class T>
resTensor3dSurface<T>::resTensor3dSurface(
    const resFieldDescriptionShortcut& fieldDesc
)
    :   resTensor<T>(fieldDesc, 3, 2, 1, false)
{
    // todo
}

template <class T>
resTensor3dSurface<T>::resTensor3dSurface(
    const resFieldDescriptionShortcut& fieldDesc,
    resHolder<T> fieldData,
    resHolder<T> quatData
)
    :   resTensor<T>(fieldDesc, fieldData, 2, 3, 2, true)
{
    // todo
}

template <class T>
resTensor3dSurface<T>::resTensor3dSurface(
    const resFieldDescriptionShortcut& fieldDesc,
    resHolder<T> fieldData
)
    :   resTensor<T>(fieldDesc, fieldData, 2, 3, 2, false)
{
    
}

template <class T>
resTensor3dSurface<T>::resTensor3dSurface(resFieldDescription* fieldDesc)
    : resTensor<T>(fieldDesc, 2, 3, 2, fieldDesc->AsPrincipal())
{
    // todo
}

template <class T>
resTensor3dSurface<T>::resTensor3dSurface(
    resFieldDescription* fieldDesc,
    resHolder<T> fieldData,
    resHolder<T> quatData
)
    :   resTensor<T>(fieldDesc, fieldData, 2, 3, 2, true)
{
    // todo
}
template <class T>
resTensor3dSurface<T>::resTensor3dSurface(
    resFieldDescription* fieldDesc,
    resHolder<T> fieldData
)
    :   resTensor<T>(fieldDesc, fieldData, 2, 3, 2, false)
{
    // todo
}

template <class T>
resTensor3dSurface<T>::resTensor3dSurface()
    :   resTensor<T>()
{
    // todo
}

template <class T>
resTensor3dSurface<T>::~resTensor3dSurface()
{
    // todo
}

template <class T>
resTensor3dSurface<T>& resTensor3dSurface<T>::operator=(const resTensor3dSurface<T>& copy)
{
    // todo
    return *this;
}

template <class T>
resQuaternion3d<T>& resTensor3dSurface<T>::PrinToGlobal3dQuat()
{
    // todo
    resQuaternion3d<T> result;
    return result;
}

template <class T>
const resQuaternion3d<T>& resTensor3dSurface<T>::ConstPrinToGlobal3dQuat() const
{
    // todo
    return 0;
}

template <class T>
resQuaternion3d<T>& resTensor3dSurface<T>::GlobalToLocal3dQuat()
{
    // todo
    resQuaternion3d<T> result;
    return result;
}

template <class T>
const resQuaternion3d<T>& resTensor3dSurface<T>::ConstGlobalToLocal3dQuat() const
{
    // todo
    return 0;
}

template <class T>
void resTensor3dSurface<T>::SetGlobalToLocalQuat(const resQuaternion<T>& quat)
{
    // todo
}
template <class T>
void resTensor3dSurface<T>::SetGlobalToLocalQuat(resQuaternion<T>* quat)
{
    // todo
}

template <class T>
void resTensor3dSurface<T>::Allocate()
{
    // todo
    
}
template <class T>
resScalar<T>* resTensor3dSurface<T>::MaxPrincipal() const
{
    // todo
    return 0;
}
template <class T>
resScalar<T>* resTensor3dSurface<T>::MidPrincipal() const
{
    // todo
    return 0;
}
template <class T>
resScalar<T>* resTensor3dSurface<T>::MinPrincipal() const
{
    // todo
    return 0;
}
template <class T>
resScalar<T>* resTensor3dSurface<T>::MaxInPlanePrincipal() const
{
    // todo
    return 0;
}
template <class T>
resScalar<T>* resTensor3dSurface<T>::MinInPlanePrincipal() const
{
    // todo
    return 0;
}
template <class T>
resScalar<T>* resTensor3dSurface<T>::OutOfPlanePrincipal() const
{
    // todo
    return 0;
}

template <class T>
resScalar<T>* resTensor3dSurface<T>::Mises() const
{
    // todo
    return 0;
}
template <class T>
resScalar<T>* resTensor3dSurface<T>::Tresca() const
{
    // todo
    return 0;
}
template <class T>
resScalar<T>* resTensor3dSurface<T>::Pressure(bool needComplexOperation ,
    resComplexDisplayEnm complexDisplay ,
    float phaseAngle ) const
{
    // todo
    return 0;
}
template <class T>
resScalar<T>* resTensor3dSurface<T>::Inv3() const
{
    // todo
    return 0;
}

// Computed components
template <class T>
resScalar<T>* resTensor3dSurface<T>::Comp(const QString& compLabel) const
{
    // todo
    return 0;
}
template <class T>
resTensor<T>* resTensor3dSurface<T>::ComputePrincipalValues() const
{
    // todo
    return 0;
}
template <class T>
resTensor<T>* resTensor3dSurface<T>::ComputeComponents() const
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
resField* resTensor3dSurface<T>::Copy() const
{
    // todo
    return new resTensor3dSurface<T>(*this);
}
template <class T>
void* resTensor3dSurface<T>::Ctor(clsReadVisitor& rv)
{
    // TODO
    return 0;
}
template <class T>
resTensor3dSurface<T>::resTensor3dSurface(const clsReadVisitor& rv)
{
    // TODO
}
template <class T>
void resTensor3dSurface<T>::DBWrite(const clsWriteVisitor& wv) const
{
    // TODO
}
template <class T>
void resTensor3dSurface<T>::InitializeMetadata(clsClassRegistrar& reg)
{
    // TODO
}
template <class T>
resTensor<T>* resTensor3dSurface<T>::operator+(const resTensor<T>& rhs) const
{
    // TODO
    return 0;
}
template <class T>
resTensor<T>* resTensor3dSurface<T>::operator-(const resTensor<T>& rhs) const
{
    // TODO
    return 0;
}
template <class T>
resTensor<T>* resTensor3dSurface<T>::operator/(const resScalar<T>& rhs) const
{
    // TODO
    return 0;
}
template <class T>
resTensor<T>* resTensor3dSurface<T>::operator+(const T rhs) const
{
    // TODO
    return 0;
}
template <class T>
resTensor<T>* resTensor3dSurface<T>::operator-(const T rhs) const
{
    // TODO
    return 0;
}
template <class T>
resTensor<T>* resTensor3dSurface<T>::operator*(const T rhs) const
{
    // TODO
    return 0;
}
template <class T>
resTensor<T>* resTensor3dSurface<T>::operator/(const T rhs) const
{
    // TODO
    return 0;
}

template <class T>
void resTensor3dSurface<T>::ScalarAdd(const resTensor<T>& lhs,
    const T rhs,
    const bool gToLTransfer)
{
    // todo
}
template <class T>
void resTensor3dSurface<T>::ScalarSub(const resTensor<T>& lhs,
    const T rhs,
    const bool gToLTransfer)
{
    // todo
}
template <class T>
void resTensor3dSurface<T>::ScalarMult(const resTensor<T>& lhs,
    const T rhs,
    const bool gToLTransfer)
{
    // todo
}
template <class T>
void resTensor3dSurface<T>::ScalarDiv(const resTensor<T>& lhs,
    const T rhs,
    const bool gToLTransfer)
{
    // todo
}
template <class T>
resField* resTensor3dSurface<T>::opPower(float exponent) const
{
    // todo
    return 0;
}
template <class T>
resField* resTensor3dSurface<T>::UnaryNegative() const
{
    // todo
    return 0;
}
template <class T>
resField* resTensor3dSurface<T>::opAbs() const
{
    // todo
    return 0;
}
template <class T>
resField* resTensor3dSurface<T>::opAmplitude() const
{
    // todo
    return 0;
}
template <class T>
resField* resTensor3dSurface<T>::opPhase() const
{
    // todo
    return 0;
}
template <class T>
resField* resTensor3dSurface<T>::opReal() const
{
    // todo
    return 0;
}
template <class T>
resField* resTensor3dSurface<T>::opImag() const
{
    // todo
    return 0;
}
template <class T>
resField* resTensor3dSurface<T>::UnaryOperation(T(*fPtr) (T), QString opLabel) const
{
    // todo
    return 0;
}
template <class T>
resField* resTensor3dSurface<T>::ComplexAtPhase(float phaseAngle) const
{
    // todo
    return 0;
}
template <class T>
resScalar<T>* resTensor3dSurface<T>::Comp(resComponentEnm comp, resFieldDescription* fieldDesc) const
{
    // TODO
    return 0;
}

#endif