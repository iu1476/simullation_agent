/* -*- mode: c++ -*- */
#ifndef omuPrimExpr_h
#define omuPrimExpr_h

//
// Begin Local Includes
//
#include <omuPrimitive.h>

//
// Forward Declarations
//

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

//
// Class definition
//

class omuPrimExpr : public omuPrimitive
{
public:
    // Constructors, Destructor

    omuPrimExpr(const QString&);
    omuPrimExpr(const omuPrimExpr&);

    virtual ~omuPrimExpr();

    //
    // From the base class
    //
    virtual QString AsString(int depth = 0) const;
    virtual bool operator==(const omuPrimitive&) const;
    virtual QString TypeString() const; // used in TypeErrorExceptions.

    //
    // Visitor Accept method
    //
    virtual void Accept(omuPrimVisitor*);

    //  nedded to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const;
    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

private:
    QString  expr;

public:

    // Messaging/Database interface
    omuPrimExpr(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

#endif  // #ifdef omuPrimExpr_h