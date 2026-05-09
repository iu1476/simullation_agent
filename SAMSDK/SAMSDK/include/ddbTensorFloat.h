#ifndef ddbTensorFloat_h
#define ddbTensorFloat_h

// Begin local includes
#include <ddbField.h>

// Forward declarations
class ddbScalarFloat;
class ddbQuaternionFloat;
class ddbTensorDouble;
template <class A> class resHolder;
typedef resHolder<float> resFieldDataFloat;
template <class A> class resTensor;
typedef resTensor<float> resTensorFlt;

class ddbTensorFloat : public ddbField
{
     friend ddbTensorFloat operator+(const ddbTensorFloat& lhs, const ddbTensorFloat& rhs);
     friend ddbTensorFloat operator-(const ddbTensorFloat& lhs, const ddbTensorFloat& rhs);
     friend ddbTensorFloat operator/(const ddbTensorFloat& lhs, const ddbScalarFloat& rhs);

     friend ddbTensorFloat operator+(const ddbTensorFloat& lhs, const float rhs);
     friend ddbTensorFloat operator+(const float lhs, const ddbTensorFloat& rhs);
     friend ddbTensorFloat operator-(const ddbTensorFloat& lhs, const float rhs);
     friend ddbTensorFloat operator-(const float lhs, const ddbTensorFloat& rhs);
     friend ddbTensorFloat operator*(const ddbTensorFloat& lhs, const float rhs);
     friend ddbTensorFloat operator*(const float lhs, const ddbTensorFloat& rhs);
     friend ddbTensorFloat operator/(const ddbTensorFloat& lhs, const float rhs);
     friend ddbTensorFloat operator/(const float lhs, const ddbTensorFloat& rhs);     
public:
     ddbTensorFloat(const resFieldShortcut& shortcut);
     ddbTensorFloat(const resField& field);
     ddbTensorFloat(resField* field);

     ddbTensorFloat(const resFieldCOW& obj);

     void allocate();

     ddbScalarFloat maxPrincipal() const;
     ddbScalarFloat midPrincipal() const;
     ddbScalarFloat minPrincipal() const;
     ddbScalarFloat maxInPlanePrincipal() const;
     ddbScalarFloat minInPlanePrincipal() const;
     ddbScalarFloat outOfPlanePrincipal() const;

     ddbScalarFloat mises() const;
     ddbScalarFloat pressure() const;
     ddbScalarFloat tresca() const;
     ddbScalarFloat inv3() const;

     ddbScalarFloat comp(const QString& compLabel) const;

     ddbTensorFloat tensorAsPrincipal() const;
     ddbTensorFloat tensorAsComponents() const;

     int numPrincipalValues() const;
     int numComponents() const;

     bool asPrincipal() const;
     
     ddbQuaternionFloat prinToGlobalQuat() const;
     ddbQuaternionFloat globalToLocalQuat() const;

     float constGet(int dataIndex, int compIndex) const;
     float& get(int dataIndex, int compIndex);
     float* get(int dataIndex);

     float constGet2(int dataIndex, int compIndex) const;
     float& get2(int dataIndex, int compIndex);
     float* get2(int dataIndex);

     void setTensor(resFieldDataFloat fieldData);
     const resTensorFlt& constTensor() const;

     void setGlobalToLocalQuat(ddbQuaternionFloat gToLQuat);
     void setPrinToGlobalQuat(ddbQuaternionFloat pToGQuat);

     ddbField opPower( const float exponent ) const;
     ddbField unaryOperation( float (*fPtr) (float), QString opLabel) const;

     operator ddbTensorDouble() const;

private:
};

#endif // ddbTensorFloat
