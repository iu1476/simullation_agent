/*   -*- mode: c++ -*-   */
#ifndef aifBCOpStatus_h
#define aifBCOpStatus_h

// Includes
// Begin local includes
#include <aifOpStatus.h>
#include <kbcCBCContainer.h>
#include <kloCLoadContainer.h>

class aifBCOpStatus: public aifOpStatus
{
public:
    aifBCOpStatus();
    void Configure(const kbcCBCContainer& bcs, const kloCLoadContainer& loads,
                   const cowListString& stepKeys);
private:
    void PopulateBCMembers(const kbcCBCContainer&);
    void PopulateLoadMembers(const kloCLoadContainer&);
    virtual int Key(typTypeTag t, const bool &usesField) const;
};

#endif /* aifBCOpStatus_h */
