#ifndef resTensor2dSurface_T
#define resTensor2dSurface_T

#include <resTensor2dSurface.h>
#include <resTypeTable.h>
#include <resTensor.T>

template <class T>
resTensor2dSurface<T>::resTensor2dSurface(const resFieldDescriptionShortcut& fieldDesc)
    :   resTensor<T>(fieldDesc, 3, 2, 1, false)
{
    // TODO
}

template <class T>
resTensor2dSurface<T>::resTensor2dSurface(
    const resFieldDescriptionShortcut& fieldDesc,
    resHolder<T> fieldData,
    resHolder<T> quatData
)
    : resTensor<T>(fieldDesc, fieldData, 2, 3, 2, true)
{
    // todo
}

template <class T>
resTensor2dSurface<T>::resTensor2dSurface(
    const resFieldDescriptionShortcut& fieldDesc,
    resHolder<T> fieldData
)
    : resTensor<T>(fieldDesc, fieldData, 2, 3, 2, false)
{
    
}

template <class T>
resTensor2dSurface<T>::resTensor2dSurface(resFieldDescription* fieldDesc)
    :   resTensor<T>(fieldDesc, 2, 3, 2, false)
{
    // todo
}

template <class T>
resTensor2dSurface<T>::resTensor2dSurface(
    resFieldDescription* fieldDesc,
    resHolder<T> fieldData,
    resHolder<T> quatData
)
    :   resTensor<T>(fieldDesc, fieldData, 2, 3, 2, true)
{
    // todo
}
template <class T>
resTensor2dSurface<T>::resTensor2dSurface(
    resFieldDescription* fieldDesc,
    resHolder<T> fieldData
)
    :   resTensor<T>(fieldDesc, fieldData, 2, 3, 2, false)
{
    // todo
}

template <class T>
resTensor2dSurface<T>::resTensor2dSurface()
    : resTensor<T>()
{
    // todo
}

template <class T>
resTensor2dSurface<T>::~resTensor2dSurface()
{
    // todo
}
template <class T>
resTensor2dSurface<T>& resTensor2dSurface<T>::operator=(const resTensor2dSurface<T>&)
{
    // todo
    return *this;
}
template <class T>
resQuaternion2d<T>& resTensor2dSurface<T>::PrinToGlobal2dQuat()
{
    // todo
    resQuaternion2d<T> result;
    return result;
}
template <class T>
const resQuaternion2d<T>& resTensor2dSurface<T>::ConstPrinToGlobal2dQuat() const
{
    // todo
    return 0;
}
template <class T>
resQuaternion2d<T>& resTensor2dSurface<T>::GlobalToLocal2dQuat()
{
    resQuaternion<T>& result = resTensor<T>::GlobalToLocalQuat();
    return static_cast<resQuaternion2d<T>&>(result); // todo
}

template <class T>
const resQuaternion2d<T>& resTensor2dSurface<T>::ConstGlobalToLocal2dQuat() const
{
    const resQuaternion<T>& result = resTensor<T>::ConstGlobalToLocalQuat();
    return static_cast<const resQuaternion2d<T>&>(result); // todo
}

template <class T>
void resTensor2dSurface<T>::SetGlobalToLocalQuat(const resQuaternion<T>& quat)
{
    // todo
}

template <class T>
void resTensor2dSurface<T>::SetGlobalToLocalQuat(resQuaternion<T>* quat)
{
    // todo
}

template <class T>
void resTensor2dSurface<T>::Allocate()
{
    // todo
    
}
template <class T>
resScalar<T>* resTensor2dSurface<T>::MaxPrincipal() const
{
    // todo
    return 0;
}
template <class T>
resScalar<T>* resTensor2dSurface<T>::MidPrincipal() const
{
    // todo
    return 0;
}
template <class T>
resScalar<T>* resTensor2dSurface<T>::MinPrincipal() const
{
    // todo
    return 0;
}
template <class T>
resScalar<T>* resTensor2dSurface<T>::MaxInPlanePrincipal() const
{
    // todo
    return 0;
}
template <class T>
resScalar<T>* resTensor2dSurface<T>::MinInPlanePrincipal() const
{
    // todo
    return 0;
}
template <class T>
resScalar<T>* resTensor2dSurface<T>::OutOfPlanePrincipal() const
{
    // todo
    return 0;
}

template <class T>
resScalar<T>* resTensor2dSurface<T>::Mises() const
{
    // todo
    return 0;
}
template <class T>
resScalar<T>* resTensor2dSurface<T>::Tresca() const
{
    // todo
    return 0;
}
template <class T>
resScalar<T>* resTensor2dSurface<T>::Pressure(bool needComplexOperation ,
    resComplexDisplayEnm complexDisplay ,
    float phaseAngle ) const
{
    // todo
    return 0;
}
template <class T>
resScalar<T>* resTensor2dSurface<T>::Inv3() const
{
    // todo
    return 0;
}

// Computed components
template <class T>
resScalar<T>* resTensor2dSurface<T>::Comp(const QString& compLabel) const
{
    // todo
    return 0;
}
template <class T>
resTensor<T>* resTensor2dSurface<T>::ComputePrincipalValues() const
{
    // todo
    return 0;
}
template <class T>
resTensor<T>* resTensor2dSurface<T>::ComputeComponents() const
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
resField* resTensor2dSurface<T>::Copy() const
{
    // todo
    return new resTensor2dSurface<T>(*this);
}
template <class T>
void* resTensor2dSurface<T>::Ctor(clsReadVisitor& rv)
{
    // TODO
    return 0;
}
template <class T>
resTensor2dSurface<T>::resTensor2dSurface(const clsReadVisitor& rv)
{
    // TODO
}
template <class T>
void resTensor2dSurface<T>::DBWrite(const clsWriteVisitor& wv) const
{
    // TODO
}
template <class T>
void resTensor2dSurface<T>::InitializeMetadata(clsClassRegistrar& reg)
{
    // TODO
}
template <class T>
resTensor<T>* resTensor2dSurface<T>::operator+(const resTensor<T>& rhs) const
{
    // TODO
    return 0;
}
template <class T>
resTensor<T>* resTensor2dSurface<T>::operator-(const resTensor<T>& rhs) const
{
    // TODO
    return 0;
}
template <class T>
resTensor<T>* resTensor2dSurface<T>::operator/(const resScalar<T>& rhs) const
{
    // TODO
    return 0;
}
template <class T>
resTensor<T>* resTensor2dSurface<T>::operator+(const T rhs) const
{
    // TODO
    return 0;
}
template <class T>
resTensor<T>* resTensor2dSurface<T>::operator-(const T rhs) const
{
    // TODO
    return 0;
}
template <class T>
resTensor<T>* resTensor2dSurface<T>::operator*(const T rhs) const
{
    // TODO
    return 0;
}
template <class T>
resTensor<T>* resTensor2dSurface<T>::operator/(const T rhs) const
{
    // TODO
    return 0;
}

template <class T>
void resTensor2dSurface<T>::ScalarAdd(const resTensor<T>& lhs,
    const T rhs,
    const bool gToLTransfer)
{
    // todo
}
template <class T>
void resTensor2dSurface<T>::ScalarSub(const resTensor<T>& lhs,
    const T rhs,
    const bool gToLTransfer)
{
    // todo
}
template <class T>
void resTensor2dSurface<T>::ScalarMult(const resTensor<T>& lhs,
    const T rhs,
    const bool gToLTransfer)
{
    // todo
}
template <class T>
void resTensor2dSurface<T>::ScalarDiv(const resTensor<T>& lhs,
    const T rhs,
    const bool gToLTransfer)
{
    // todo
}
template <class T>
resField* resTensor2dSurface<T>::opPower(float exponent) const
{
    // todo
    return 0;
}
template <class T>
resField* resTensor2dSurface<T>::UnaryNegative() const
{
    // todo
    return 0;
}
template <class T>
resField* resTensor2dSurface<T>::opAbs() const
{
    // todo
    return 0;
}
template <class T>
resField* resTensor2dSurface<T>::opAmplitude() const
{
    // todo
    return 0;
}
template <class T>
resField* resTensor2dSurface<T>::opPhase() const
{
    // todo
    return 0;
}
template <class T>
resField* resTensor2dSurface<T>::opReal() const
{
    // todo
    return 0;
}
template <class T>
resField* resTensor2dSurface<T>::opImag() const
{
    // todo
    return 0;
}
template <class T>
resField* resTensor2dSurface<T>::UnaryOperation(T(*fPtr) (T), QString opLabel) const
{
    // todo
    return 0;
}
template <class T>
resField* resTensor2dSurface<T>::ComplexAtPhase(float phaseAngle) const
{
    // todo
    return 0;
}
template <class T>
resScalar<T>* resTensor2dSurface<T>::Comp(resComponentEnm comp, resFieldDescription* fieldDesc) const
{
    // TODO
    return 0;
}

#endif