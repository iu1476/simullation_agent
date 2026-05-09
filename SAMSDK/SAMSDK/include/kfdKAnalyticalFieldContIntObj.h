/* -*- mode: c++ -*- */
#ifndef kfdKAnalyticalFieldContainerIntObj_h
#define kfdKAnalyticalFieldContainerIntObj_h

// Includes

// Begin Local Includes
#include <basShortcut.h>
#include <kfdCAnalyticalFieldCont.h>
#include <kfdKFieldShortcut.h>
#include <omuDictIntObjInst.h>

// Forward declarations

// Class definition
class kfdKAnalyticalFieldContainerIntObj: public omuDictIntObjStrABC
{
  public:

    kfdKAnalyticalFieldContainerIntObj(const kfdKAnalyticalFieldContainerShortcut&);
    virtual ~kfdKAnalyticalFieldContainerIntObj();

    // Dictionary functions

    virtual int Length() const;
    virtual omuPrimitive* Subscript(const QString &) const;
    virtual int Assign(const QString&, omuPrimitive* value);
    virtual int Remove(const QString&);

    virtual omuPrimList* Values() const;
    virtual cowListString Keys() const;
    virtual omuPrimList* Items() const;

    virtual bool HasKey(const QString&) const;
    virtual omuPrimitive* ChangeKey(const QString&, const QString&);
    virtual bool AdditionalChangeKeyVerification(const QString&, const QString&) const;
    virtual bool ProcessDeltaQuery() const;
    virtual omuPrimitive * SummaryRow(const QString& ,int& ) const ;

    virtual omuPrimitive* Summary() const;

    virtual omuPrimitive* Copy() const;

    const kfdKAnalyticalFieldContainerShortcut& Shortcut() const { return shortcut; }
    const omuShortcut &BaseShortcut() const { return shortcut; }

    // Return interface object given the name
    virtual omuPrimitive* GetIntObj(const QString&) const;
    virtual QString CommandPath( const QString&, const QString&, omuArguments&) const;

protected:
    // Data member
    kfdKAnalyticalFieldContainerShortcut shortcut;
};

#endif  // #ifdef kadK_AnalyticalFieldContainerIntObj_h
