#ifndef ddbDdbStepContainer_h
#define ddbDdbStepContainer_h

// Begin local includes
#include <ddbDdbStep.h>
#include <kprCStepContainerShortcut.h>
#include <ddrModelShortcut.h>
#include <kprCStepContainer.h>

// Forward declarations
class ddbDdbStepContainerIT;

// Class definition

class ddbDdbStepContainer
{
public:
    ddbDdbStepContainer(
        const kprCStepContainerShortcut&,
        const ddrModelShortcut&
    );

    ddbDdbStep operator[](const QString&) const;
    void insert(const QString&, const ddbDdbStep&);
    const kprCAnalysisProductEnm AnalysisProduct() const;

    int size() const;
    bool isEmpty() const;
    bool isMember(const QString& stepName) const;
    const QString& lastStepName() const;

    ddbDdbStepContainerIT createIterator() const;

    const kprCStepContainer& container() const;
    kprCStepContainerShortcut Shortcut() const { return shortcut; }

    static void UpdatePropagatingContainers(ddrDdbContainer& ddbCont,
        const ddrModelShortcut& model,
        const kprCStepContainerShortcut& scs);

private:
    kprCStepContainerShortcut shortcut;
    ddrModelShortcut model;
};

class ddbDdbStepContainerIT
{
public:
    ddbDdbStepContainerIT(const kprCStepContainer& cont,
        const kprCStepContainerShortcut& sc,
        const ddrModelShortcut& m);

    void first();
    void next();
    bool isDone();

    QString currentKey() const;
    ddbDdbStep currentValue() const;

private:
    kprCStepContainerIT iter;
    kprCStepContainerShortcut shortcut;
    ddrModelShortcut model;
};

#endif