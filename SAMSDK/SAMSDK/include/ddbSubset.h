#ifndef ddbSubset_h
#define ddbSubset_h

// Begin local includes
#include <rgnCSubsetDataShortcut.h>
#include <cowListInt.h>
#include <cowCOW.h>

class ddbSubset
{
public:
    ddbSubset(const rgnCSubsetDataShortcut& shortcut);

    int numMembers() const;
    int meshIndex() const;
    int classIndex() const;
    int subsetIndex() const;
    resSetTypeEnm subsetType() const;

    cowListInt members() const;
    cowListInt facets() const;

    rgnCSubsetDataShortcut Shortcut() const { return shortcut; }

    bool operator== (ddbSubset& rhs);
    bool operator!= (ddbSubset& rhs);

private:
    rgnCSubsetDataShortcut shortcut;
};

COWCOW_DECL(ddbSubset);

#endif