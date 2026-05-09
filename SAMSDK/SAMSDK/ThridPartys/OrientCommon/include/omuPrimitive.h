#ifndef omuPrimitive_h
#define omuPrimitive_h

//
// Begin Local Includes
//
#include <typTypeTag.h>
#include <idbUtils.h>
#include <QString>
#include <clsUid.h>

//
// Forward Declarations
//
class omuPrimitive;
class omuPrimVisitor;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;
//
// Class definition
//

class omuPrimitive
{
public:
    virtual ~omuPrimitive();

    // Is this primitive a particular type?
    // A char is used to discriminate the type.
    // A list of the type chars is in omuPrimitive.C
    bool IsType(char) const;
    char Type() const { return type; };
    virtual QString TypeString() const; // used in TypeErrorExceptions.

    // Return a String object in python syntax for 
    // this object. This interface is used for printing
    // and journaling.
    virtual QString AsString(int depth = 0) const = 0;
    virtual QString AsRepr() const;

    //
    // Equality operator.
    //
    virtual bool operator==(const omuPrimitive&) const = 0;
    bool operator!=(const omuPrimitive&) const;

    //
    // Visitor Accept method
    //
    virtual void Accept(omuPrimVisitor*) = 0;

    virtual omuPrimitive* Copy() const = 0;

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    
    omuPrimitive* DeepCopy() const {
        return (omuPrimitive*)DDBDeepCopyPtr(this, DynTypeId());
    }

    bool IsA(typTypeTag) const;

protected:
    omuPrimitive(char _type)
        :type(_type) {}

    char type;

public:

    // Messaging/Database interface
    omuPrimitive(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

#endif // !omuPrimitive_h

