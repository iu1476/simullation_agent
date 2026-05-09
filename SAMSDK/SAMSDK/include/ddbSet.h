#ifndef ddbSet_h
#define ddbSet_h

// Begin local includes
#include <cowListInt.h>
#include <rgnCSetDataShortcut.h>
#include <odiCEnums.h>
#include <rgnCResEnum.h>
#include <cowCOW.h>

// Forward declarations
class ddbSubset;
class rgnCSetData;

// Class definition

class ddbSet
{
public:
    ddbSet(const rgnCSetDataShortcut& shortcut);
    ddbSet();

    int numSubsets() const;
    ddbSubset subSet(int subsetIndex) const;
    ddbSubset subSet(int partIndex, int classIndex, resSetTypeEnm type) const;

    resSetTypeEnm setType() const;
    bool internalSet() const;
    bool unsortedSet() const;

    QString setLabel() const;

    const rgnCSetData& set() const;

    rgnCSetDataShortcut Shortcut() const { return shortcut; }

    int setIndex() const;

private:
    rgnCSetDataShortcut shortcut;
};

COWCOW_DECL(ddbSet);
COWLIST_DECL(ddbSet, ddbLocalSetList);

#endif // ddbSet_h