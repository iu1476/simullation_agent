#ifndef kprCStepNameProcedurePair_h
#define kprCStepNameProcedurePair_h

// Begin local includes
#include <typTypeTag.h>
#include <clsUid.h>
#include <QString>
#include <clsxo1DArrayList.h>
#include <clsIntCOW.h>
#include <kprCStep.h>

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

struct kprCStepNameProcedurePair
{
    kprCStepNameProcedurePair() : procedure(0), m_ClsUid(clsUid::AllocateUid()) {}

    QString stepName; // 8, 1; 16, 2
    kprCStepCOW procedure; // 24

    clsUid m_ClsUid;

    // Database interface
    kprCStepNameProcedurePair(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
};

CLSxo1DARRAYLIST_DECL(kprCStepNameProcedurePair, kprCStepNameProcedurePairList);

COWCOW_DECL(kprCStepNameProcedurePair);

#endif