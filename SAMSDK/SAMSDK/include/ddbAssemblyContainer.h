#ifndef ddbAssemblyContainer_h
#define ddbAssemblyContainer_h

// Includes

// Begin local includes

#include <ddbAssembly.h>
#include <odiKAssemblyContainerShortcut.h>
#include <odiKAssemblyContainer.h>

// Forward declarations
class ddbAssemblyContainerIT;

// Class definition

class ddbAssemblyContainer
{
public:
    ddbAssemblyContainer(odiKAssemblyContainerShortcut shortcut);

    ddbAssembly operator[](const QString& name) const;
    ddbAssembly get(const QString& name) const;
    void insert(const QString& name, const ddbAssembly& ddbAssembly);
    void remove(const QString& name);
    int size() const;
    bool isEmpty() const;

    ddbAssemblyContainerIT createIterator() const;

    odiKAssemblyContainerShortcut Shortcut() const { return shortcut; }

private:
    odiKAssemblyContainerShortcut shortcut;
};

class ddbAssemblyContainerIT
{
public:
    ddbAssemblyContainerIT(const odiKAssemblyContainer& assemblyCont,
        const odiKAssemblyContainerShortcut& container);

    void first();
    void next();
    bool isDone();

    ddbAssembly currentValue() const;
    QString currentKey() const;

private:
    odiKAssemblyContainerIT iter;
    odiKAssemblyContainerShortcut shortcut;
};

#endif // ddbAssemblyContainer_h