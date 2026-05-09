/*   -*- mode: c++ -*-   */
#ifndef aifFieldOpStatus_h
#define aifFieldOpStatus_h

// Includes

// Begin local includes
#include <aifOpStatus.h>
#include <kpfCFieldContainer.h>

// Forward declarations

// Class definition

class aifFieldOpStatus: public aifOpStatus
{
public:
    aifFieldOpStatus();

    void Configure(const kpfCFieldContainer& fields,
                   const cowListString& stepKeys);

private:

    void PopulateMembers(const kpfCFieldContainer&);
    virtual int Key(typTypeTag t, const bool &usesField) const;
};

#endif /* aifFieldOpStatus_h */
