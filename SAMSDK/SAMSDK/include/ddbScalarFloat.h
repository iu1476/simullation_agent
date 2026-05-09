#ifndef ddbScalarFloat_h
#define ddbScalarFloat_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: ddbScalarFloat.h
//
// Description:  scalar float api object
//
// Includes

// Begin local includes
#include <ddbField.h>

// Forward declarations
template <class A> class resHolder;
typedef resHolder<float> resFieldDataFloat;
template <class A> class resScalar;
typedef resScalar<float> resScalarFlt;
class ddbScalarDouble;

// Class definition

class ddbScalarFloat : public ddbField
{
    friend ddbScalarFloat operator+(const ddbScalarFloat& lhs, const ddbScalarFloat& rhs);
    friend ddbScalarFloat operator-(const ddbScalarFloat& lhs, const ddbScalarFloat& rhs);
    friend ddbScalarFloat operator*(const ddbScalarFloat& lhs, const ddbScalarFloat& rhs);
    friend ddbScalarFloat operator/(const ddbScalarFloat& lhs, const ddbScalarFloat& rhs);

    friend ddbScalarFloat operator+(const ddbScalarFloat& lhs, const float rhs);
    friend ddbScalarFloat operator+(const float lhs, const ddbScalarFloat& rhs);
    friend ddbScalarFloat operator-(const ddbScalarFloat& lhs, const float rhs);
    friend ddbScalarFloat operator-(const float lhs, const ddbScalarFloat& rhs);
    friend ddbScalarFloat operator*(const ddbScalarFloat& lhs, const float rhs);
    friend ddbScalarFloat operator*(const float lhs, const ddbScalarFloat& rhs);
    friend ddbScalarFloat operator/(const ddbScalarFloat& lhs, const float rhs);
    friend ddbScalarFloat operator/(const float lhs, const ddbScalarFloat& rhs);
public:

    ddbScalarFloat(const resFieldShortcut& shortcut);
    ddbScalarFloat(const resField& field);
    ddbScalarFloat(resField* field);

    ddbScalarFloat(const resFieldCOW& obj);

    void allocate();
    float constGet(int i) const;
    float constGet2(int i) const;
    const float* getDataPointer() const;
    const float* getDataPointer2() const;
    float constGet(int i, int j) const; //second arg just for consistency with other fields
    float constGet2(int i, int j) const;
    float operator[](int) const;
    float& operator[](int);
    void setScalar(resFieldDataFloat);
    const resScalarFlt& constScalar() const;

    ddbField opPower(const float exponent) const;
    ddbField unaryOperation(float (*fPtr) (float), QString opLabel) const;

    operator ddbScalarDouble() const;

private:
};

#endif // ddbScalarFloat