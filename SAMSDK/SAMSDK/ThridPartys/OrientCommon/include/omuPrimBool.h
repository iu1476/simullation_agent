/* -*- mode: c++ -*- */
#ifndef omuPrimBool_h
#define omuPrimBool_h

//
// Begin Local Includes
//
#include <omuPrimEnum.h>

//
// Forward Declarations
//
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;


template <int Inst>
class omuPrimBool : public  omuPrimEnum<bool, Inst>
{
public:
    omuPrimBool()
        :omuPrimEnum<bool, Inst>() {};
    omuPrimBool(bool val)
        :omuPrimEnum<bool, Inst>(val) {}

    omuPrimBool(const omuPrimEnumBase& val)
        :omuPrimEnum<bool, Inst>(val) {}

    virtual ~omuPrimBool();

    virtual omuPrimitive* Copy() const;

    virtual void Accept(omuPrimVisitor*);

    // Messaging/database interface
    static typTypeTag TypeId();
    virtual typTypeTag DynTypeId() const;

public:

    // Messaging/Database interface
    omuPrimBool(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

#endif  // #ifdef omuPrimBool_h