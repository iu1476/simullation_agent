/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: omu_PrimBoolean.h
// 
// Description:
//     An omuPrimitive object that repesents a python Boolean in an argment list.
//
//     This object can be used in three ways. 
//         1. When it is returned from an interface object (alone or in a
//            omu_PrimTuple,omu_PrimList, or omu_PrimDictionary)
//            it will be converted to a python Boolean.
//         2. As part of an omu_Argument list used to build a commnad
//            it will be printed as the string True or False (no quotes). 
//         3. As part of an argment list passed to an interface object
//            it can be retrieved like this:
//              omu_PrimBoolean val;
//              args.Begin();
//              args.Get(val);
//              args.End();
//            here the usual argument checking will happen if the parameter
//            in that position in the argument list is not None, an exception
//            will be thrown.
//
//


#ifndef omuPrimBoolean_h
#define omuPrimBoolean_h

class omuPrimVisitor;
//
// Begin Local Includes
//

#include <cowCOW.h>
#include <omuPrimitive.h>
#include <clsIntCOW.h>

class omuPrimBoolean : public omuPrimitive
{
  public:
    // Constructors, Destructor
    omuPrimBoolean(bool val) 
	: m_value(val), omuPrimitive('b') {};

    // virtuals from the base class.
    virtual QString AsString(int depth=0) const;
    virtual bool operator==(const omuPrimitive &) const;
    virtual void Accept(omuPrimVisitor *);
    virtual omuPrimitive  *Copy () const;
    virtual QString TypeString() const; // used in TypeErrorExceptions.

    // operator so that the test 
    // if (b) will work
    operator bool() const {return m_value;}

public:
    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

public:

    // Messaging/Database interface
    static void CowDtor(clsIntCOW* cow);
    omuPrimBoolean(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:
    bool m_value;
    clsUid m_ClsUid;
};

COWCOW2_DECL(omuPrimBoolean, cowVirtual);

#endif  // #ifdef omu_PrimBoolean_h
