#ifndef ddbTensorDouble_h
#define ddbTensorDouble_h

// Begin local includes
#include <ddbField.h>

// Forward declarations
class ddbScalarDouble;
class ddbQuaternionDouble;
class ddbTensorFloat;
template <class A> class resHolder;
typedef resHolder<double> resFieldDataDouble;
template <class A> class resTensor;
typedef resTensor<double> resTensorDbl;

class ddbTensorDouble : public ddbField
{
    friend ddbTensorDouble operator+(const ddbTensorDouble& lhs, const ddbTensorDouble& rhs);
    friend ddbTensorDouble operator-(const ddbTensorDouble& lhs, const ddbTensorDouble& rhs);
    friend ddbTensorDouble operator/(const ddbTensorDouble& lhs, const ddbScalarDouble& rhs);

    friend ddbTensorDouble operator+(const ddbTensorDouble& lhs, const double rhs);
    friend ddbTensorDouble operator+(const double lhs, const ddbTensorDouble& rhs);
    friend ddbTensorDouble operator-(const ddbTensorDouble& lhs, const double rhs);
    friend ddbTensorDouble operator-(const double lhs, const ddbTensorDouble& rhs);
    friend ddbTensorDouble operator*(const ddbTensorDouble& lhs, const double rhs);
    friend ddbTensorDouble operator*(const double lhs, const ddbTensorDouble& rhs);
    friend ddbTensorDouble operator/(const ddbTensorDouble& lhs, const double rhs);
    friend ddbTensorDouble operator/(const double lhs, const ddbTensorDouble& rhs);
public:
    ddbTensorDouble(const resFieldShortcut& shortcut);
    ddbTensorDouble(const resField& field);
    ddbTensorDouble(resField* field);

    ddbTensorDouble(const resFieldCOW& obj);

    void allocate();

    ddbScalarDouble maxPrincipal() const;
    ddbScalarDouble midPrincipal() const;
    ddbScalarDouble minPrincipal() const;
    ddbScalarDouble maxInPlanePrincipal() const;
    ddbScalarDouble minInPlanePrincipal() const;
    ddbScalarDouble outOfPlanePrincipal() const;

    ddbScalarDouble mises() const;
    ddbScalarDouble pressure() const;
    ddbScalarDouble tresca() const;
    ddbScalarDouble inv3() const;

    ddbScalarDouble comp(const QString& compLabel) const;

    ddbTensorDouble tensorAsPrincipal() const;
    ddbTensorDouble tensorAsComponents() const;

    int numPrincipalValues() const;
    int numComponents() const;

    bool asPrincipal() const;

    ddbQuaternionDouble prinToGlobalQuat() const;
    ddbQuaternionDouble globalToLocalQuat() const;

    double constGet(int dataIndex, int compIndex) const;
    double& get(int dataIndex, int compIndex);
    double* get(int dataIndex);

    double constGet2(int dataIndex, int compIndex) const;
    double& get2(int dataIndex, int compIndex);
    double* get2(int dataIndex);

    void setTensor(resFieldDataDouble fieldData);
    const resTensorDbl& constTensor() const;

    void setGlobalToLocalQuat(ddbQuaternionDouble gToLQuat);
    void setPrinToGlobalQuat(ddbQuaternionDouble pToGQuat);

    ddbField opPower(const double exponent) const;
    ddbField unaryOperation(double (*fPtr) (double), QString opLabel) const;

    operator ddbTensorFloat() const;

private:
};

#endif // ddbTensorDouble