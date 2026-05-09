/*   -*- mode: c++ -*-   */
#ifndef aifOpStatus_h
#define aifOpStatus_h

// Includes

// Begin local includes
#include <cowListString.h>
#include <cowMapInt2ListInt.h>
#include <typTypeTag.h>

// Forward declarations

// Class definition


class aifOpStatus
{
public:
    aifOpStatus();
    bool OpNew(typTypeTag t, const QString& step) const;
    void ForceOpNew(int stepIndex);

protected:

    cowListString steps; // 8
    cowMapInt2ListInt opStatus; // 40, See impl file for description

    void InitializeMembers(const cowListString& stepKeys, int nKeywords);
    virtual int Key(typTypeTag t, const bool& usesField) const = 0;

};

#endif /* aifOpStatus_h */