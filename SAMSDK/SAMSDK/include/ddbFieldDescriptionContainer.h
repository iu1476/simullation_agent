#ifndef ddbFieldDescriptionContainer_h
#define ddbFieldDescriptionContainer_h

// Includes

// Begin local includes
#include <ddbFieldDescription.h>
#include <resFieldDescContainerShortcut.h>
#include <resFieldDescriptionContainer.h>

// Forward declarations
class ddbFieldDescriptionContainerIT;

// Class definition

class ddbFieldDescriptionContainer
{
public:

    ddbFieldDescriptionContainer(const resFieldDescriptionContainerShortcut& sc);

    ddbFieldDescription get(int) const;
    void insert(int, const ddbFieldDescription&);

    int size() const;
    bool isEmpty() const;
    bool isMember(int key) const;
    void flush() const;
    void release(int key) const;
    void release() const;

    ddbFieldDescriptionContainerIT createIterator() const;

    resFieldDescriptionContainerShortcut Shortcut() const { return shortcut; }
private:
    resFieldDescriptionContainerShortcut shortcut;
};

class ddbFieldDescriptionContainerIT
{
public:
    ddbFieldDescriptionContainerIT(
        const resFieldDescriptionContainer& cont,
        const resFieldDescriptionContainerShortcut& sc);

    void first();
    void next();
    bool isDone();

    int currentKey() const;
    ddbFieldDescription currentValue() const;

private:
    resFieldDescriptionContainerIT iter;
    resFieldDescriptionContainerShortcut shortcut;

    // Disable
    ddbFieldDescriptionContainerIT& operator=(const ddbFieldDescriptionContainerIT& copy);

};

#endif