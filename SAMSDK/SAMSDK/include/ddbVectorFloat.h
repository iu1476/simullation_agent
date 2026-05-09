#ifndef ddbVectorFloat_h
#define ddbVectorFloat_h

// Begin local includes
#include <ddbField.h>

// Forward declarations
template <class A> class resHolder;
typedef resHolder<float> resFieldDataFloat;
template <class A> class resVector;
typedef resVector<float> resVectorFlt;
class ddbQuaternionFloat;
class ddbMatrixFloat;
class ddbScalarFloat;
class ddbVectorDouble;

class ddbVectorFloat : public ddbField
{
    friend ddbVectorFloat operator+(const ddbVectorFloat& lhs, const ddbVectorFloat& rhs);
    friend ddbVectorFloat operator-(const ddbVectorFloat& lhs, const ddbVectorFloat& rhs);

    friend ddbVectorFloat operator+(const ddbVectorFloat& lhs, const float rhs);
    friend ddbVectorFloat operator+(const float lhs, const ddbVectorFloat& rhs);
    friend ddbVectorFloat operator-(const ddbVectorFloat& lhs, const float rhs);
    friend ddbVectorFloat operator-(const float lhs, const ddbVectorFloat& rhs);
    friend ddbVectorFloat operator*(const ddbVectorFloat& lhs, const float rhs);
    friend ddbVectorFloat operator*(const float lhs, const ddbVectorFloat& rhs);
    friend ddbVectorFloat operator/(const ddbVectorFloat& lhs, const float rhs);
    friend ddbVectorFloat operator/(const float lhs, const ddbVectorFloat& rhs);
public:
    ddbVectorFloat(const resFieldShortcut& shortcut);
    ddbVectorFloat(const resField& field);
    ddbVectorFloat(resField* field);

    ddbVectorFloat(const resFieldCOW& obj);

    void allocate();
    ddbQuaternionFloat toQuaternion(const ddbFieldDescription& desc) const;
    ddbMatrixFloat toMatrix(int rows, int cols) const;

    ddbScalarFloat magnitude() const;
    ddbScalarFloat comp(const QString& compLabel) const;

    float constGet(int dataIndex, int compIndex) const;
    const float* constGet(int dataIndex) const;

    float& get(int dataIndex, int compIndex);
    float* get(int dataIndex);

    float constGet2(int dataIndex, int compIndex) const;
    const float* constGet2(int dataIndex) const;

    float& get2(int dataIndex, int compIndex);
    float* get2(int dataIndex);

    void setVector(resFieldDataFloat fieldData);
    const resVectorFlt& constVector() const;

    ddbField opPower(const float exponent) const;
    ddbField unaryOperation(float (*fPtr) (float), QString opLabel) const;

    operator ddbVectorDouble() const;

    ddbQuaternionFloat globalToLocalQuat() const;

private:
};

#endif // ddbVectorFloat