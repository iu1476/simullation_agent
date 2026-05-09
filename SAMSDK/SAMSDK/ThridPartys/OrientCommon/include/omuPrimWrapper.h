/*   -*- mode: c++ -*-   */
#ifndef omuPrimWrapper_h
#define omuPrimWrapper_h

// Begin local includes
#include <omuPrimPath.h> 
#include <omuPrimStrDictionary.h>

//
// Forward Declarations.
//
class omuPrimitive;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

//////// class declaration ////////
//
class omuPrimWrapper : public omuPrimitive
{

public: 


    omuPrimWrapper (uint _tt, void *_v)
	: objType(_tt), 
	  objectPtr(_v), 
	  omuPrimitive('w')
    { }

    ~omuPrimWrapper();

    // Data Access functions
    uint ObjectType() const	{ return objType; }

    const void *ObjectPtr() const   { return objectPtr; }

    // virtuals from the base class.
    virtual QString AsString(int depth=0) const;
    virtual bool operator==(const omuPrimitive &) const;
    virtual void Accept(omuPrimVisitor *);
    virtual omuPrimitive  *Copy () const;
    virtual QString TypeString() const; // used in TypeErrorExceptions.

    void SetDict (omuPrimDictionary<QString> _dict) {memberDict = _dict;}
    const omuPrimDictionary<QString> & GetDict ()const {return memberDict;}
    
    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
private:
    uint  objType;
    void *objectPtr;
    omuPrimStrDictionary memberDict;

public:

    // Messaging/Database interface
    omuPrimWrapper(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

#endif /* omu_PrimWrapper_h */

