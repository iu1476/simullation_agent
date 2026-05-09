#ifndef ddbScalarBool_h
#define ddbScalarBool_h

// Begin local includes
#include <ddbField.h>

// Forward declarations
template <class A> class resHolder;
typedef resHolder<bool> resFieldDataBool;
template <class A> class resScalar;
class resScalarBool;

// Class definition

class ddbScalarBool : public ddbField
{
public:

    ddbScalarBool(const resFieldShortcut& shortcut);
    ddbScalarBool(const resField& field);
    ddbScalarBool(resField* field);
    ddbScalarBool(const resFieldCOW& obj);

    void allocate();
    bool constGet(int i) const;
    bool constGet2(int i) const;
    bool constGet(int i, int j) const; //second arg for consistency with other fields
    bool constGet2(int i, int j) const;
    bool operator[](int) const;
    bool& operator[](int);
    void setScalar(resFieldDataBool);
    const resScalarBool& constScalar() const;

    ddbScalarBool operator=(const ddbField& fld);

private:
};

#endif // ddbScalarBool_h