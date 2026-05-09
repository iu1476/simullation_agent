/* -*- mode: c++ -*- */
#ifndef omuPrimString_h
#define omuPrimString_h


//
// Begin Local Includes
//

#include <omuPrimitive.h>
//
// Forward Declarations
//
class omuPrimEnumBase;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;
//
// Class definition
//

class omuPrimString : public omuPrimitive
{

public:
    // Constructors, Destructor

    omuPrimString(const QString &);
    omuPrimString(const omuPrimEnumBase&);
    omuPrimString(int);
    omuPrimString(uint);
    omuPrimString(double);
    virtual ~omuPrimString();

    //
    // From the base class
    //
    virtual QString AsString(int depth = 0) const;
    virtual bool operator==(const omuPrimitive &) const;
    virtual QString TypeString() const; // used in TypeErrorExceptions.

    // Return a const char * from this string.
    // This object cannot be deleted by the client
    const QString& AsCharPtr() const ;

    // Create and orphan String from by slicing the string from
    // i to j.
    omuPrimString *Slice(int i, int j) const;

    // Concatenate to the end of the string
    void Concat(const omuPrimString &);
    
    QChar operator[](int i) const;
    int Length() const;

    //
    // Visitor Accept method
    //
    virtual void Accept(omuPrimVisitor *);

    //  nedded to support cow_List of omu primitive cows
    virtual omuPrimitive  *Copy() const;

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

private:
    QString string;

public:

    // Messaging/Database interface
    omuPrimString(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

#endif  // #ifdef omu_PrimString_h
