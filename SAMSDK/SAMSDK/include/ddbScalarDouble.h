#ifndef ddbScalarDouble_h
#define ddbScalarDouble_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: ddbScalarDouble.h
//
// Description:  Root results object on ddb
//
// Includes

// Begin local includes
#include <ddbField.h>
// Forward declarations
template <class A> class resHolder;
typedef resHolder<double> resFieldDataDouble;
class ddbScalarFloat;
template <class A> class resScalar;
typedef resScalar<double> resScalarDbl;

// Class definition

class ddbScalarDouble : public ddbField
{
    friend ddbScalarDouble operator+(const ddbScalarDouble& lhs, const ddbScalarDouble& rhs);
    friend ddbScalarDouble operator-(const ddbScalarDouble& lhs, const ddbScalarDouble& rhs);
    friend ddbScalarDouble operator*(const ddbScalarDouble& lhs, const ddbScalarDouble& rhs);
    friend ddbScalarDouble operator/(const ddbScalarDouble& lhs, const ddbScalarDouble& rhs);

    friend ddbScalarDouble operator+(const ddbScalarDouble& lhs, const double rhs);
    friend ddbScalarDouble operator+(const double lhs, const ddbScalarDouble& rhs);
    friend ddbScalarDouble operator-(const ddbScalarDouble& lhs, const double rhs);
    friend ddbScalarDouble operator-(const double lhs, const ddbScalarDouble& rhs);
    friend ddbScalarDouble operator*(const ddbScalarDouble& lhs, const double rhs);
    friend ddbScalarDouble operator*(const double lhs, const ddbScalarDouble& rhs);
    friend ddbScalarDouble operator/(const ddbScalarDouble& lhs, const double rhs);
    friend ddbScalarDouble operator/(const double lhs, const ddbScalarDouble& rhs);
public:

    ddbScalarDouble(const resFieldShortcut& shortcut);
    ddbScalarDouble(const resField& field);
    ddbScalarDouble(resField* field);

    ddbScalarDouble(const resFieldCOW& obj);

    void allocate();
    double constGet(int i) const;
    double constGet2(int i) const;
    double constGet(int i, int j) const; //second arg for consistency with other fields
    double constGet2(int i, int j) const;
    const double* getDataPointer() const;
    const double* getDataPointer2() const;
    double operator[](int) const;
    double& operator[](int);
    void setScalar(resFieldDataDouble);
    const resScalarDbl& constScalar() const;

    ddbField opPower(const double exponent) const;
    ddbField unaryOperation(double (*fPtr) (double), QString opLabel) const;

    operator ddbScalarFloat() const;

private:
};

#endif // ddbScalarDouble