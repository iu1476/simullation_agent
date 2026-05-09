#ifndef ddbQuaternionDouble_h
#define ddbQuaternionDouble_h

// Begin local includes
#include <ddbField.h>

// Forward declarations
template <class A> class resHolder;
typedef resHolder<double> resFieldDataDouble;
class ddbVectorDouble;
class ddbQuaternionFloat;
template <class A> class resQuaternion;
typedef resQuaternion<double> resQuaternionDbl;

class ddbQuaternionDouble : public ddbField
{
public:
    ddbQuaternionDouble(const resFieldShortcut& shortcut);
    ddbQuaternionDouble(resField* field);
    ddbQuaternionDouble(const resField& field);

    ddbQuaternionDouble(const resFieldCOW& obj);

    int dimension() const;
    ddbVectorDouble toVector(const ddbFieldDescription& fieldDesc) const;

    double constGet(int dataIndex, int compIndex) const;
    const double* constGet(int dataIndex) const;
    double& get(int dataIndex, int compIndex);
    double* get(int dataIndex);

    double constGet2(int dataIndex, int compIndex) const;
    const double* constGet2(int dataIndex) const;
    double& get2(int dataIndex, int compIndex);
    double* get2(int dataIndex);

    void allocate();

    void setQuaternion(resFieldDataDouble fieldData);
    const resQuaternionDbl& constQuaternion() const;

    operator ddbQuaternionFloat() const;

private:
};

#endif // ddbQuaternionDouble