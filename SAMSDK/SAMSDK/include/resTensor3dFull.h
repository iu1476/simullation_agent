#ifndef resTensor3dFull_h
#define resTensor3dFull_h

// Begin local includes
#include <BasicConstants.h>
#include <resTensor.h>
#include <resQuaternion3d.h>
#include <resScalar.h>
#include <typTypeTag.h>

#include <clsUid.h>

#include <math.h>
// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

template <class T>
class resTensor3dFull : public resTensor<T>
{
public:
     resTensor3dFull( const resFieldDescriptionShortcut& fieldDesc );
     resTensor3dFull( const resFieldDescriptionShortcut& fieldDesc,
		       resHolder<T> fieldData,
		       resHolder<T> quatData );
     resTensor3dFull( const resFieldDescriptionShortcut& fieldDesc,
		       resHolder<T> fieldData );
     resTensor3dFull( resFieldDescription* fieldDesc );
     resTensor3dFull( resFieldDescription* fieldDesc,
		       resHolder<T> fieldData,
		       resHolder<T> quatData );
     resTensor3dFull( resFieldDescription* fieldDesc,
		       resHolder<T> fieldData );

     resTensor3dFull();

     ~resTensor3dFull();

     resTensor3dFull<T>& operator=( const resTensor3dFull<T> &rhs );

     resQuaternion3d<T>& PrinToGlobal3dQuat();
     const resQuaternion3d<T>& ConstPrinToGlobal3dQuat() const;

     resQuaternion3d<T>& GlobalToLocal3dQuat();
     const resQuaternion3d<T>& ConstGlobalToLocal3dQuat() const;

     void SetGlobalToLocalQuat( const resQuaternion<T>& quat);
     void SetGlobalToLocalQuat( resQuaternion<T>* quat );

     void Allocate();

     // Direct invariants
     resScalar<T>* MaxPrincipal() const;
     resScalar<T>* MidPrincipal() const;
     resScalar<T>* MinPrincipal() const;
     resScalar<T>* MaxInPlanePrincipal() const;
     resScalar<T>* MinInPlanePrincipal() const;
     resScalar<T>* OutOfPlanePrincipal() const;

     // Computed invariants
     resScalar<T>* Mises() const;
     resScalar<T>* Tresca() const;
     resScalar<T>* Pressure(bool needComplexOperation = false,
			     resComplexDisplayEnm complexDisplay = res_COMPLEX_MAGNITUDE,
			     float phaseAngle = 0.0) const;
     resScalar<T>* Inv3() const;

     // Computed components
     resScalar<T>* Comp(const QString& compLabel) const;

     resTensor<T>* ComputePrincipalValues() const;

     resTensor<T>* ComputeComponents() const;

     virtual resField* Copy() const;

     virtual typTypeTag DynTypeId() const;
     static typTypeTag TypeId();     

     // Database interface
     static void* Ctor(clsReadVisitor& rv);
     resTensor3dFull(const clsReadVisitor& rv);
     virtual void DBWrite(const clsWriteVisitor& wv) const;
     static void InitializeMetadata(clsClassRegistrar& rv);

     resTensor<T>* operator+( const resTensor<T>& rhs ) const;
     resTensor<T>* operator-( const resTensor<T>& rhs ) const;
     resTensor<T>* operator/( const resScalar<T>& rhs ) const;
     resTensor<T>* operator+( const T rhs ) const;
     resTensor<T>* operator-( const T rhs ) const;
     resTensor<T>* operator*( const T rhs ) const;
     resTensor<T>* operator/( const T rhs ) const;

     void ScalarAdd( const resTensor<T>& lhs,
		     const T rhs,
		     const bool gToLTransfer);

     void ScalarSub( const resTensor<T>& lhs,
		     const T rhs,
		     const bool gToLTransfer );

     void ScalarMult( const resTensor<T>& lhs,
		      const T rhs,
		      const bool gToLTransfer );

     void ScalarDiv( const resTensor<T>& lhs,
		     const T rhs,
		     const bool gToLTransfer );

     resField* opPower( float exponent) const;
     resField* UnaryNegative() const;
     resField* opAbs() const;
     resField* opAmplitude() const;
     resField* opPhase() const;
     resField* opReal() const;
     resField* opImag() const;
     resField* UnaryOperation( T (*opPtr) (T), QString opLabel) const;

     resField* ComplexAtPhase( float phaseAngle ) const;

private:
     inline T MaxAbsPrin( const T* data ) const;
     inline T MaxPrin( const T* data ) const;
     inline T MinPrin( const T* data ) const;

     resScalar<T>* Comp(resComponentEnm comp, resFieldDescription* fieldDesc) const;

private:
    clsUid m_ClsUid;
};

template <class T>
inline T
resTensor3dFull<T>::MaxAbsPrin( const T* data ) const
{
     T maxPrin = static_cast<T>(-FLT_MAX);

     maxPrin = maxPrin > fabs(data[0]) ? maxPrin : fabs(data[0]);
     maxPrin = maxPrin > fabs(data[1]) ? maxPrin : fabs(data[1]);
     maxPrin = maxPrin > fabs(data[2]) ? maxPrin : fabs(data[2]);

     return maxPrin;
}

template <class T>
inline T
resTensor3dFull<T>::MaxPrin( const T* data ) const
{
    return  data[0];
}

template <class T>
inline T
resTensor3dFull<T>::MinPrin( const T* data ) const
{
    return  data[2];
}

#define RESTENSOR3DFULL_DECL(TYPE,NAME)\
typedef resTensor3dFull<TYPE> NAME;

#endif // #ifndef resTensor3dFull_h
