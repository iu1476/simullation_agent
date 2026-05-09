/* -*- mode: c++ -*- */
#ifndef kprKStepContainerIntObj_h
#define kprKStepContainerIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: kprK_StepContainerIntObj.h
//
// Description: Step container interface object class.
//

// Includes

// Begin Local Includes

#include <QString>
#include <omuDictIntObjInst.h>
#include <basNewModelShortcut.h>
#include <kprKStepContainerShortcut.h>

// Forward declarations 
class kprCStep;
class kprCAnalysisStep;
class kprCStepContainer;

// Class definition

class kprKStepContainerIntObj : public omuDictIntObjStrABC
{
public:

    kprKStepContainerIntObj(const basNewModelShortcut&, const kprKStepContainerShortcut&);
    virtual omuPrimitive* Copy() const;

    // Dictionary functions

    virtual int Length() const;
    virtual omuPrimitive* Subscript(const QString& key) const;
    virtual int Assign(const QString& key, omuPrimitive* value);
    virtual int Remove(const QString& key);

    virtual omuPrimList* Values() const;
    virtual cowList<QString> Keys() const;
    virtual omuPrimList* Items() const;
    virtual omuPrimitive* Summary() const;
    virtual omuPrimitive* ChangeKey(
        const QString& oldKey, const QString& newKey);
    virtual bool HasKey(const QString&) const;

    virtual bool ProcessDeltaQuery() const;
    virtual omuPrimitive* SummaryRow(const QString& key, int&) const;

    omuPrimitive* GetIntObj(const QString&) const;

    // Static member functions
    static QString UpdatePropagatingContainers(
        basMdb&,
        const basNewModelShortcut&,
        const kprCStepContainer&,
        const QString& suppressResumeStepName,
        bool suppressStep = false,
        bool maintainAttributes = false
    );

    static QString UpdatePropagatingContainers(
        basMdb& mdb,
        const basNewModelShortcut& ms,
        const kprKStepContainerShortcut& scs,
        bool maintainAttributes = false
    ) 
    {
        return UpdatePropagatingContainers(
            mdb, 
            ms, 
            scs.ConstGet(mdb), 
            QString(), 
            false, 
            maintainAttributes
        );
    }

    static const char* TypeName();
    const omuShortcut& BaseShortcut() const { return stepsShortcut; }

    static omuShortcut GetStepSC(const QString&);
    static omuShortcut GetUnsuppressedStepSC(const QString&);

private:
    QString GeneralSolutionControls(const kprCAnalysisStep&) const;

private:

    static omuInterfaceObj::methodTable methods[1];
    static omuInterfaceObj::memberTable members[1];

    // Data members

    basNewModelShortcut modelShortcut;
    kprKStepContainerShortcut stepsShortcut;
};

#endif  // #ifdef kprK_StepContainerIntObj_h