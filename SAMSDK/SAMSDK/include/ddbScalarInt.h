#ifndef ddbScalarInt_h
#define ddbScalarInt_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: ddbScalarInt.h
//
// Description:  Root results object on ddb
//
// Includes

// Begin local includes
#include <ddbField.h>

// Forward declarations
template <class A> class resHolder;
typedef resHolder<int> resFieldDataInt;
template <class A> class resScalar;
typedef resScalar<int> resScalarInt;

// Class definition

class ddbScalarInt : public ddbField
{
    friend ddbScalarInt operator+(const ddbScalarInt& lhs, const ddbScalarInt& rhs);
    friend ddbScalarInt operator-(const ddbScalarInt& lhs, const ddbScalarInt& rhs);
    friend ddbScalarInt operator*(const ddbScalarInt& lhs, const ddbScalarInt& rhs);
    friend ddbScalarInt operator/(const ddbScalarInt& lhs, const ddbScalarInt& rhs);

    friend ddbScalarInt operator+(const ddbScalarInt& lhs, const int rhs);
    friend ddbScalarInt operator+(const int lhs, const ddbScalarInt& rhs);
    friend ddbScalarInt operator-(const ddbScalarInt& lhs, const int rhs);
    friend ddbScalarInt operator-(const int lhs, const ddbScalarInt& rhs);
    friend ddbScalarInt operator*(const ddbScalarInt& lhs, const int rhs);
    friend ddbScalarInt operator*(const int lhs, const ddbScalarInt& rhs);
    friend ddbScalarInt operator/(const ddbScalarInt& lhs, const int rhs);
    friend ddbScalarInt operator/(const int lhs, const ddbScalarInt& rhs);
public:

    ddbScalarInt(const resFieldShortcut& shortcut);
    ddbScalarInt(const resField& field);
    ddbScalarInt(resField* field);
    ddbScalarInt(const resFieldCOW& obj);

    void allocate();
    int constGet(int i) const;
    int constGet2(int i) const;
    int constGet(int i, int j) const; //second arg for consistency with other fields
    int constGet2(int i, int j) const;
    int operator[](int) const;
    int& operator[](int);
    void setScalar(resFieldDataInt);
    const resScalarInt& constScalar() const;

    ddbScalarInt operator=(const ddbField& fld);

private:
};

#endif // ddbScalarInt_h