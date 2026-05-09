#ifndef ddbStepContainer_h
#define ddbStepContainer_h

// Begin local includes
#include <ddbStep.h>
#include <resStepContainerShortcut.h>
#include <resStepContainer.h>

// Forward declarations
class ddbStepContainerIT;

// Class definition

class ddbStepContainer
{
public:
    ddbStepContainer(const resStepContainerShortcut&);

    ddbStep operator[](const QString&) const;
    void insert(const QString&, const ddbStep&);

    int size() const;
    bool isEmpty() const;

    void flush() const;
    void release(const QString& key) const;
    void release() const;

    ddbStepContainerIT createIterator() const;

    resStepContainerShortcut Shortcut() const { return shortcut; }

private:
    resStepContainerShortcut shortcut;
};

class ddbStepContainerIT
{
public:
    ddbStepContainerIT(const resStepContainer& cont,
        const resStepContainerShortcut& sc);

    void first();
    void next();
    bool isDone();

    QString currentKey() const;
    ddbStep currentValue() const;

private:
    resStepContainerIT iter;
    resStepContainerShortcut shortcut;
};
#endif