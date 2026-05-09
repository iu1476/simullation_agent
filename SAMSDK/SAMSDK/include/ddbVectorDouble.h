#ifndef ddbVectorDouble_h
#define ddbVectorDouble_h

// Begin local includes
#include <ddbField.h>

// Forward declarations
template <class A> class resHolder;
typedef resHolder<double> resFieldDataDouble;
template <class A> class resVector;
typedef resVector<double> resVectorDbl;
class ddbQuaternionDouble;
class ddbScalarDouble;
class ddbVectorFloat;

class ddbVectorDouble : public ddbField
{
    friend ddbVectorDouble operator+(const ddbVectorDouble& lhs, const ddbVectorDouble& rhs);
    friend ddbVectorDouble operator-(const ddbVectorDouble& lhs, const ddbVectorDouble& rhs);

    friend ddbVectorDouble operator+(const ddbVectorDouble& lhs, const double rhs);
    friend ddbVectorDouble operator+(const double lhs, const ddbVectorDouble& rhs);
    friend ddbVectorDouble operator-(const ddbVectorDouble& lhs, const double rhs);
    friend ddbVectorDouble operator-(const double lhs, const ddbVectorDouble& rhs);
    friend ddbVectorDouble operator*(const ddbVectorDouble& lhs, const double rhs);
    friend ddbVectorDouble operator*(const double lhs, const ddbVectorDouble& rhs);
    friend ddbVectorDouble operator/(const ddbVectorDouble& lhs, const double rhs);
    friend ddbVectorDouble operator/(const double lhs, const ddbVectorDouble& rhs);

public:
    ddbVectorDouble(const resFieldShortcut& shortcut);
    ddbVectorDouble(const resField& field);
    ddbVectorDouble(resField* field);

    ddbVectorDouble(const resFieldCOW& obj);

    void allocate();
    ddbQuaternionDouble toQuaternion(const ddbFieldDescription& desc) const;

    ddbScalarDouble magnitude() const;
    ddbScalarDouble comp(const QString& compLabel) const;

    double constGet(int dataIndex, int compIndex) const;
    const double* constGet(int dataIndex) const;

    double& get(int dataIndex, int compIndex);
    double* get(int dataIndex);

    double constGet2(int dataIndex, int compIndex) const;
    const double* constGet2(int dataIndex) const;

    double& get2(int dataIndex, int compIndex);
    double* get2(int dataIndex);


    void setVector(resFieldDataDouble fieldData);
    const resVectorDbl& constVector() const;

    ddbField opPower(const double exponent) const;
    ddbField unaryOperation(double (*fPtr) (double), QString opLabel) const;

    operator ddbVectorFloat() const;

    ddbQuaternionDouble globalToLocalQuat() const;
private:
};

#endif // ddbVectorDouble