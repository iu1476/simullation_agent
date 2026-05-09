#ifndef resTensor2dSurface_h
#define resTensor2dSurface_h

#include <math.h>
// Begin local includes
#include <BasicConstants.h>
#include <resTensor.h>
#include <resScalar.h>
#include <resQuaternion2d.h>
#include <typTypeTag.h>

#include <clsUid.h>

// Forward declarations
class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

template <class T>
class resTensor2dSurface : public resTensor<T>
{
public:
     resTensor2dSurface( const resFieldDescriptionShortcut& fieldDesc );
     resTensor2dSurface( const resFieldDescriptionShortcut& fieldDesc,
			  resHolder<T> fieldData,
			  resHolder<T> quatData );
     resTensor2dSurface( const resFieldDescriptionShortcut& fieldDesc,
			  resHolder<T> fieldData );

     resTensor2dSurface( resFieldDescription* fieldDesc );
     resTensor2dSurface( resFieldDescription* fieldDesc,
			  resHolder<T> fieldData,
			  resHolder<T> quatData );
     resTensor2dSurface( resFieldDescription* fieldDesc,
			  resHolder<T> fieldData );

     resTensor2dSurface();

     ~resTensor2dSurface();

     resTensor2dSurface<T>& operator=( const resTensor2dSurface<T>& );

     resQuaternion2d<T>& PrinToGlobal2dQuat();
     const resQuaternion2d<T>& ConstPrinToGlobal2dQuat() const;

     resQuaternion2d<T>& GlobalToLocal2dQuat();
     const resQuaternion2d<T>& ConstGlobalToLocal2dQuat() const;


     void SetGlobalToLocalQuat(const resQuaternion<T>& quat);
     void SetGlobalToLocalQuat(resQuaternion<T>* quat);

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
     resTensor2dSurface(const clsReadVisitor& rv);
     virtual void DBWrite(const clsWriteVisitor& wv) const;
     static void InitializeMetadata(clsClassRegistrar& reg);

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
     resField* UnaryOperation( T (*fPtr) (T), QString opLabel) const;

     resField* ComplexAtPhase( float phaseAngle ) const;

private:
     void EigenExtract( resTensor<T>* newPtr,
			        double compData[][2],
			        const int index,
			        const int ) const;

     resScalar<T>* Comp(resComponentEnm comp, resFieldDescription* fieldDesc) const;

     inline T MaxAbsPrin( const T* data ) const;
     inline T MaxPrin( const T* data ) const;
     inline T MinPrin( const T* data ) const;

private:
    clsUid m_ClsUid;
};

template <class T>
inline T
resTensor2dSurface<T>::MaxAbsPrin( const T* data ) const
{
     T maxPrin = -static_cast<T>(FLT_MAX);
     maxPrin = maxPrin > fabs(data[0]) ? maxPrin : data[0];
     maxPrin = maxPrin > fabs(data[1]) ? maxPrin : data[1];

     return maxPrin;
}

template <class T>
inline T
resTensor2dSurface<T>::MaxPrin( const T* data ) const
{
    return  data[0];
}

template <class T>
inline T
resTensor2dSurface<T>::MinPrin( const T* data ) const
{
    return  data[1];
}

#define RESTENSOR2DSURFACE_DECL(TYPE,NAME)\
typedef resTensor2dSurface<TYPE> NAME;

#endif // #ifndef resTensor2dSurface_h
