#ifndef ddbFieldContainer_h
#define ddbFieldContainer_h

// Begin local includes
#include <ddbField.h>
#include <resFieldContainerShortcut.h>
#include <resFieldContainer.h>

// Forward declarations
class ddbFieldContainerIT;

// Class definition

class ddbFieldContainer
{
public:

    ddbFieldContainer(const resFieldContainerShortcut& sc);

    ddbField get(int) const;
    void insert(int, const ddbField&);

    int size() const;
    bool isEmpty() const;
    bool isMember(int key) const;
    void flush() const;
    void release(int key) const;
    void release() const;

    resFieldContainerShortcut Shortcut() const { return shortcut; }

    ddbFieldContainerIT createIterator() const;

private:
    resFieldContainerShortcut shortcut;
};

class ddbFieldContainerIT
{
public:
    ddbFieldContainerIT(const resFieldContainer& fieldCont,
        const resFieldContainerShortcut& sc);
    void first();
    void next();

    bool isDone() const;

    ddbField currentValue() const;
    int currentKey() const;
private:
    resFieldContainerIT iter;
    resFieldContainerShortcut shortcut;

    // Disable
    ddbFieldContainerIT& operator=(const ddbFieldContainerIT& copy);
};

#endif