#ifndef ddbPartContainer_h
#define ddbPartContainer_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: ddbPartContainer.h
//
// Description:  Root results object on ddb
//
// Includes

// Begin local includes

#include <ddbPart.h>
#include <odiKPartContainerShortcut.h>
#include <odiKPartContainer.h>

// Forward declarations
class ddbPartContainerIT;

// Class definition

class ddbPartContainer
{
public:
    ddbPartContainer(odiKPartContainerShortcut shortcut);

    ddbPart operator[](const QString& name) const;
    ddbPart get(const QString& name) const;
    void insert(const QString& name, const ddbPart& ddbPart);
    void remove(const QString& name);
    int size() const;
    bool isEmpty() const;
    bool isMember(const QString& key) const;
    void flush() const;
    void release(const QString& key) const;
    void release() const;

    ddbPartContainerIT createIterator() const;

    odiKPartContainerShortcut Shortcut() const { return shortcut; }

private:
    odiKPartContainerShortcut shortcut;
};

class ddbPartContainerIT
{
public:
    ddbPartContainerIT(const odiKPartContainer& partCont,
        const odiKPartContainerShortcut& container);

    void first();
    void next();
    bool isDone();

    ddbPart currentValue() const;
    QString currentKey() const;

private:
    odiKPartContainerIT iter;
    odiKPartContainerShortcut shortcut;
};

#endif // ddbPartContainer_h