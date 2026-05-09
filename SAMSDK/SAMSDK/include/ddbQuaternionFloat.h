#ifndef ddbQuaternionFloat_h
#define ddbQuaternionFloat_h

// Begin local includes
#include <ddbField.h>

// Forward declarations
template <class A> class resHolder;
typedef resHolder<float> resFieldDataFloat;
class ddbVectorFloat;
class ddbQuaternionDouble;
template <class A> class resQuaternion;
typedef resQuaternion<float> resQuaternionFlt;

class ddbQuaternionFloat : public ddbField
{
public:
    ddbQuaternionFloat(const resFieldShortcut& shortcut);
    ddbQuaternionFloat(resField* field);
    ddbQuaternionFloat(const resField& field);

    ddbQuaternionFloat(const resFieldCOW& obj);

    int dimension() const;
    ddbVectorFloat toVector(const ddbFieldDescription& fieldDesc) const;

    float constGet(int dataIndex, int compIndex) const;
    const float* constGet(int dataIndex) const;
    float& get(int dataIndex, int compIndex);
    float* get(int dataIndex);

    float constGet2(int dataIndex, int compIndex) const;
    const float* constGet2(int dataIndex) const;
    float& get2(int dataIndex, int compIndex);
    float* get2(int dataIndex);

    void allocate();

    void setQuaternion(resFieldDataFloat fieldData);
    const resQuaternionFlt& constQuaternion() const;

    operator ddbQuaternionDouble() const;

    bool operator== (const ddbQuaternionFloat& rhs);
    bool operator== (const odiKFieldData& rhs);

private:
};

#endif // ddbQuaternionFloat