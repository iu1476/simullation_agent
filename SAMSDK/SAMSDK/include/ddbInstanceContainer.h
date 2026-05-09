#ifndef ddbInstanceContainer_h
#define ddbInstanceContainer_h
//
// Begin local includes
//
#include <ddbBaseInstance.h>
#include <ddbPartInstance.h>
#include <odiKInstanceContainerShortcut.h>
#include <odiKInstanceContainer.h>

// Forward declarations
class ddbInstanceContainerIT;

// Class definition

class ddbInstanceContainer
{
public:
    ddbInstanceContainer(odiKInstanceContainerShortcut shortcut);

    ddbBaseInstance operator[](const QString& name) const;
    ddbBaseInstance get(const QString& name) const;
    void insert(const QString& name, const ddbPartInstance& ddbPartInstance);
    void remove(const QString& name);
    int size() const;
    bool isEmpty() const;
    bool isMember(const QString& name) const;

    ddbInstanceContainerIT createIterator() const;

    odiKInstanceContainerShortcut Shortcut() const { return shortcut; }

private:
    odiKInstanceContainerShortcut shortcut;
};

class ddbInstanceContainerIT
{
public:
    ddbInstanceContainerIT(const odiKInstanceContainer& instanceCont,
        const odiKInstanceContainerShortcut& container);

    void first();
    void next();
    bool isDone();

    ddbBaseInstance currentValue() const;
    QString currentKey() const;

private:
    odiKInstanceContainerIT iter;
    odiKInstanceContainerShortcut shortcut;
};

#endif // ddbInstanceContainer_h