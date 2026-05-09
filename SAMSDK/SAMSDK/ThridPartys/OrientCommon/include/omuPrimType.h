/* -*- mode: c++ -*- */
#ifndef omuPrimType_h
#define omuPrimType_h

//
// Begin Local Includes
#include <omuPrimitive.h>

class omuPrimVisitor;
class omuInterfaceObj;

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;


//
// Class definition
//
enum omuObjectToDisplayTypeEnm
{
    omu_NONE,
    omu_PART,
    omu_ASSEMBLY,
    omu_SKETCH,
    omu_ODB,
    omu_XY_PLOT,
    omu_STUB,
    omu_DETAIL_PLOT,
    omu_NODISPLAY
};

class omuPrimType : public omuPrimitive
{
public:
    omuPrimType();
    // default constructor, creates a type that matches any type.

    omuPrimType(const omuInterfaceObj&);
    // Construct the type object for an interface object.
    ~omuPrimType();

    bool SameType(const omuInterfaceObj&) const;
    // comparison with an interface object
    // returns true if this type object represents the same type as the
    // type of the interface object.

    bool SameType(const omuPrimType&) const;
    // comparison with another type object
    // returns true if this type object represents the same type as the
    // other type object.

    QString TypeName() const { return typeString; }

    omuObjectToDisplayTypeEnm DisplayType() const { return ConverStringToType(typeString); }

    static QString ConverTypeToString(const omuObjectToDisplayTypeEnm&);
    static omuObjectToDisplayTypeEnm ConverStringToType(const QString&);

    //
    // Virtuals from the base class.
    //
    virtual QString AsString(int depth = 0) const;
    virtual bool operator==(const omuPrimitive&) const;
    virtual QString TypeString() const; // used in TypeErrorExceptions.
    virtual void Accept(omuPrimVisitor*);

    //  nedded to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const;

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    omuPrimType(const QString& s) :
        omuPrimitive('t'), typeString(s) {}
    omuPrimType(omuObjectToDisplayTypeEnm otd) :
        omuPrimitive('t'), typeString(ConverTypeToString(otd)) {}
    // Construct the type object for a string. this is should only be
    // used in construction from python type object. 

private:
    QString typeString; // The name of the type that this object represents.

public:

    // Messaging/Database interface
    omuPrimType(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

#endif  // #ifdef omuPrimType_h