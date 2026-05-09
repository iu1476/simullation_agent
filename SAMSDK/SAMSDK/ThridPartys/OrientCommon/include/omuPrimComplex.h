/* -*- mode: c++ -*- */
#ifndef omuPrimComplex_h
#define omuPrimComplex_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: omuPrimComplex.h
//
// Description:
//
//    This class provides an encapsulation of a complex number in python
//    syntax.  It is primarily used when the omuArgument class is used to pass
//    arguments in comands.
//


//
// Begin Local Includes
//

#include <omuPrimitive.h>
#include <omiComplex.h>


//
// Forward Declarations
//

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;


//
// Class definition
//

class omuPrimComplex : public omuPrimitive
{
public:

    // Constructors and destructor:

    omuPrimComplex(const omiComplex&);
    omuPrimComplex(const omuPrimComplex&);

    virtual ~omuPrimComplex();

    // Inherited methods:

    virtual bool operator==(const omuPrimitive&) const;
    virtual QString AsString(int depth = 0) const;
    virtual QString TypeString() const;	// used in TypeErrorExceptions

    // Access interface:

    omiComplex GetValue() const { return (complexNum); }

    // Visitor Accept method:

    virtual void Accept(omuPrimVisitor*);

    // Method for copying an omuPrimComplex object (needed to support cow_List
    // of omu primitive cows):

    virtual omuPrimitive* Copy() const;

    // Messaging/database interface:

    virtual typTypeTag      DynTypeId() const;
    static typTypeTag       TypeId();

private:

    omiComplex complexNum;

public:

    // Messaging/Database interface
    omuPrimComplex(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

#endif  // #ifdef omuPrimComplex_h