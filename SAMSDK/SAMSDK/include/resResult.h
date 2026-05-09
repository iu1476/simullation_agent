/* -*- mode: c++ -*- */
#ifndef resResult_h
#define resResult_h

// Begin local includes
#include <cowMap.h>
#include <resStepContainer.h>
#include <kprCStepShortcut.h>
#include <ddrResult.h>

#include <typTypeTag.h>

#include <clsUid.h>

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// Forward declarations
class resStep;

class resResult : public ddrResult
{
public:
    resResult();
    ~resResult();

    //     bool operator==(const resResult&) const;
    //     bool operator!=(const resResult&) const;

    resStep& step(const QString& stepName);
    const resStep& constStep(const QString& stepName) const;

    resStepContainer& step() { return stepMap; }

    const resStepContainer& constStep() const { return stepMap; }

    void Step(
        const kprCStepShortcut& step, 
        ddrDdb& ddb,
        const ddrDdbContainer& ddbCont
    );

    QString name() const { return resultname; }

    virtual ddrResult* Copy() const;

    // For dynamic casting only
    virtual typTypeTag DynTypeId() const;
    static typTypeTag  TypeId();

public: // Database interface
    resResult(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;


private:
    QString resultname; // 16
    QString modelname; // 32, 4; 40, 5
    resStepContainer stepMap; // 48

    clsUid m_ClsUid;
};


#endif