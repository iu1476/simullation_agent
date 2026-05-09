/*   -*- mode: c++ -*-   */
#ifndef kprCStepContainer_h
#define kprCStepContainer_h

// Begin local includes
#include <clsClassMetadata.h>
#include <clsUid.h>
#include <clsxpListString.h>
#include <cowListString.h>
#include <kprCAnalysisStep.h>
#include <kprCInitialStep.h>
#include <kprCTypeUtils.h>
#include <mdlIdRepositoryOfCows.h>
#include <omuShortcut.h>
#include <typTypeTag.h>

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// Step map

MDLIDREPOSITORY_OFCOWS_DECL(QString, kprCStep, kprCStepRepositoryBase);

// Step container

class kprCStepContainer : public kprCStepRepositoryBase
{
public:

    kprCStepContainer();
    ~kprCStepContainer();

    bool Remove(const QString&);
    bool Insert(const QString&, const kprCStep&);
    bool Insert(const QString&, kprCStep*);  //adopt insert method
    bool InsertAfter(const QString&, const QString&,
        const kprCAnalysisStep&, bool noSequencer = false); // Hack for ODB, as
// sequencer is not set up to handle a restart, where the first step on the ODB file
// is not actually the first step in the analysis.
    void Clear();

    const QString& LastStep() const { return order.Last(); }

    void SetInitialStep(const QString&, const kprCInitialStep&);

    void ChangeKey(const QString&, const QString&);

    virtual mdlExtension* Copy() const;

    // Query

    cowList<QString> Keys() const { return order; }
    cowList<QString> UnsuppressedKeys() const;
    kprCAnalysisProductEnm AnalysisProduct() const;
    kprCTurbulenceModelEnm TurbulenceModel() const;
    kprCEnergyEquationEnm EnergyEquation() const;
    bool Nlgeom(const QString& stepName) const;
    bool HasUnsuppressedAnalysisStep() const;

    void AssertValid() const;

    bool HasLoadCase(const QString&) const;

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    static kprCStepContainer Load(const clsReadVisitor& rv);
    static void Dump(const kprCStepContainer& col, const clsWriteVisitor& wv);

private:

    clsxpListString order; // 104

public:

    // Messaging/Database interface
    kprCStepContainer(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);
    void NewUid();

private:

    clsUid m_ClsUid;
};

// Iterator class

class kprCStepContainerIT
{
public:

    kprCStepContainerIT(const kprCStepContainer& c)
        :steps(c), iter(c.Keys()) { }

    void First() { iter.First(); }
    void Next() { iter.Next(); }
    bool IsDone() { return iter.IsDone(); }
    QString CurrentKey()   const
    {
        return iter.CurrentItem();
    }
    const kprCStep& CurrentValue() const
    {
        return steps.ConstGet(iter.CurrentItem());
    }

private:
    const kprCStepContainer& steps;
    cowListStringIT iter;
};

enum
{
    e_steps,
    e_stepsorder
};

#endif /* kprC_StepContainer_h */