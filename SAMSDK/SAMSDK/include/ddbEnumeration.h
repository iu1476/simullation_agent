#ifndef ddbEnumeration_h
#define ddbEnumeration_h

// Includes

// Begin local includes
#include <resResultEnum.h>
#include <ddbField.h>
// Forward declarations
template <class A> class resHolder;
typedef resHolder<resResultEnm> resFieldDataEnm;
// Class definition


class ddbEnumeration : public ddbField
{
public:

    ddbEnumeration(resFieldShortcut shortcut);
    ddbEnumeration(const resField& field);
    ddbEnumeration(resField* field);

    void allocate();
    void setEnum(resFieldDataEnm);
    const resFieldDataEnm& constEnum() const;
    resResultEnm operator[](int) const;
    resResultEnm& operator[](int);

    ddbEnumeration operator=(const ddbField& fld);

private:
    ddbEnumeration(const ddbField& fld);
};

#endif // ddbEnumeration