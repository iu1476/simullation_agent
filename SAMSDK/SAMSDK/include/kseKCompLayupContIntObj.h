/* -*- mode: c++ -*- */

#ifndef kseKCompositeLayupContainerIntObj_h
#define kseKCompositeLayupContainerIntObj_h

// Begin local includes
#include <omuSeqIntObj.h>
#include <basShortcut.h>
#include <ftrPrimaryObjShortcut.h>
#include <kseKPartAttributeListShortcut.h>
#include <omuDictIntObjInst.h>

class kseKCompositeLayupContainerIntObj : public omuDictIntObjStrABC
{
public:
    kseKCompositeLayupContainerIntObj(
        const kseKCompositeLayupContainerShortcut&,
        const ftrPrimaryObjShortcut&
    );
    virtual ~kseKCompositeLayupContainerIntObj();

    // Dictionary functions
    virtual int Length() const;
    virtual omuPrimitive* Subscript(const QString&) const;
    virtual int Assign(const QString&, omuPrimitive* value);
    virtual int Remove(const QString&);

    virtual omuPrimList* Values() const;
    virtual cowListString Keys() const;
    virtual omuPrimList* Items() const;

    virtual bool HasKey(const QString&) const;
    virtual omuPrimitive* ChangeKey(const QString&, const QString&);
    virtual bool AdditionalChangeKeyVerification(const QString&, const QString&) const;
    virtual bool ProcessDeltaQuery() const;
    virtual omuPrimitive* SummaryRow(const QString&, int&) const;

    virtual omuPrimitive* Summary() const;

    virtual omuPrimitive* Copy() const;

    virtual omuPrimitive* GetIntObj(const QString&) const;

    virtual QString CommandPath(
        const QString& path,
        const QString& method,
        omuArguments&
    ) const;

private:
    kseKCompositeLayupContainerShortcut shortcut;
    ftrPrimaryObjShortcut poShortcut;
};

#endif  // #ifdef kseKCompositeLayupContainerIntObj_h