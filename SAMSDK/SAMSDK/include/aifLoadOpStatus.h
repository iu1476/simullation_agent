/*   -*- mode: c++ -*-   */
#ifndef aifLoadOpStatus_h
#define aifLoadOpStatus_h

// Includes

// Begin local includes
#include <aifOpStatus.h>
#include <kloCLoadContainer.h>

// Forward declarations
class akwModelInfo;

// Class definition

class aifLoadOpStatus : public aifOpStatus
{
public:
    aifLoadOpStatus();

    void Configure(const kloCLoadContainer& loads,
        const cowListString& stepKeys,
        const akwModelInfo&);
    bool OpNew(const kloCLoad& load, const QString& stepName) const;

private:

    void PopulateMembers(const kloCLoadContainer&);
    void ResolveOverlapRegions(const kloCLoadContainer&,
        const akwModelInfo&);

    virtual int Key(typTypeTag t, const bool& usesField) const;

};

#endif /* aifLoadOpStatus_h */