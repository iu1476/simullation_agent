#ifndef ddbSetList_h
#define ddbSetList_h

// Begin local includes
#include <rgnCSetDataList.h>
#include <rgnCSetDataListShortcut.h>
#include <ddbSet.h>

// Forward declarations
class ddbSetListIT;

class ddbSetList
{
public:
    ddbSetList(const rgnCSetDataListShortcut& sc);

    ddbSet operator[](int i) const;
    ddbSet get(int i) const;

    ddbSet append(const ddbSet& set);

    int length() const;
    bool isEmpty() const;
    bool isMember(const QString&, const resSetTypeEnm&) const;

    void flush() const;
    void release(int key) const;
    void release() const;

    ddbSetListIT createIterator() const;

    rgnCSetDataListShortcut Shortcut() const { return shortcut; }
private:
    rgnCSetDataListShortcut shortcut;
};

class ddbSetListIT
{
public:
    ddbSetListIT(const rgnCSetDataList& setList,
        const rgnCSetDataListShortcut& shortcut);

    void first();
    void next();
    bool isDone();

    const ddbSet currentItem() const;

private:
    rgnCSetDataListIT iter;
    rgnCSetDataListShortcut shortcut;
};

#endif