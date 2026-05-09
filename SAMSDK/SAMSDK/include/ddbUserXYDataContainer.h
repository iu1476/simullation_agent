#ifndef ddbUserXYDataContainer_h
#define ddbUserXYDataContainer_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: ddbUserXYDataContainer.h
//
// Description:  Root uddults object on ddb
//
// Includes

// Begin local includes

#include <ddbUserXYData.h>
#include <uddUserXYDataContainerShortcut.h>
#include <uddUserXYDataContainer.h>
#include <cowListString.h>
#include <cow2DArrayString.h>

// Forward declarations
class ddbUserXYDataContainerIT;

// Class definition

class ddbUserXYDataContainer
{
public:
    ddbUserXYDataContainer(const uddUserXYDataContainerShortcut&);

    ddbUserXYData operator[](const QString&) const;
    void insert(const QString&, const ddbUserXYData&);
    //    void remove(const QString&);

    ddbUserXYData CreateXYDataInContainer(const QString& name, int size = 0);

    int size() const;
    bool isEmpty() const;
    bool isMember(const QString& name) const;
    cowListString keys() const;
    cow2DArrayString summary() const;

    ddbUserXYDataContainerIT createIterator() const;

    uddUserXYDataContainerShortcut Shortcut() const { return shortcut; }

private:
    uddUserXYDataContainerShortcut shortcut;
};

class ddbUserXYDataContainerIT
{
public:
    ddbUserXYDataContainerIT(const uddUserXYDataContainer& cont,
        const uddUserXYDataContainerShortcut& sc);

    inline void first();
    inline void next();
    inline bool isDone();

    inline QString currentKey() const;
    inline ddbUserXYData currentValue() const;

private:
    uddUserXYDataContainerIT iter;
    uddUserXYDataContainerShortcut shortcut;
};

inline
void ddbUserXYDataContainerIT::first()
{
    iter.First();
}

inline
void ddbUserXYDataContainerIT::next()
{
    iter.Next();
}

inline
bool ddbUserXYDataContainerIT::isDone()
{
    return iter.IsDone();
}

inline
QString ddbUserXYDataContainerIT::currentKey() const
{
    return iter.CurrentKey();
}

inline
ddbUserXYData ddbUserXYDataContainerIT::currentValue() const
{
    return ddbUserXYData(uddUserXYDataInCShortcut(shortcut, iter.CurrentKey()));
}

#endif