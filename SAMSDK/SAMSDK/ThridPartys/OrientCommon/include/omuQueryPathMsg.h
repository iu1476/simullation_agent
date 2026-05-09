/*   -*- mode: c++ -*-   */
#ifndef omuQueryPathMsg_h
#define omuQueryPathMsg_h

// Begin local includes
#include <omuPrimPath.h> 

//
// Forward Declarations.
//
class omuPrimitive;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;


//////// class declaration ////////
//
class omuQueryPathMsg
{

public:


    omuQueryPathMsg(omuPrimPath* _p, omuPrimitive* _v, bool deltaFlag = false)
        :   path(_p), value(_v), valueIsDelta(deltaFlag) {}

    virtual ~omuQueryPathMsg();

    // Data Access functions
    omuPrimPath* Path() const
    {
        return path;
    }

    const omuPrimitive* Value() const
    {
        return value;
    }

    bool ValueIsDelta() const
    {
        return valueIsDelta;
    }

    // Messaging/database interface

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

private:
    omuPrimPath* path;
    omuPrimitive* value;
    bool valueIsDelta;

public:

    // Messaging/Database interface
    omuQueryPathMsg(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};


#endif /* omuQueryPathMsg_h */