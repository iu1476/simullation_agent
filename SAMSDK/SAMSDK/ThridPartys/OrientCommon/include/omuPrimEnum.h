#ifndef omuPrimEnum_h
#define omuPrimEnum_h

//
// Begin Local Includes
//
#include <omuPrimitive.h>
#include <cowCOW.h>
#include <cowMapString2Uint.h>
#include <cowListString.h>
#include <cowMapUtils.h>
#include <clsIntCOW.h>
//
// Forward Declarations
//
class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;
//
// Class definition
//
class omuPrimEnumBase : public omuPrimitive
{
  public:
    omuPrimEnumBase();

    omuPrimEnumBase(const QString &value)
	:   omuPrimitive('c'), 
        stringValue(value)
    {

    }

    virtual ~omuPrimEnumBase();
    virtual bool SetValue(const QString&);   // set value from name
    virtual bool SetValue(const char*);   // set value from name
    const QString& GetString() const;

    virtual QString AsString(int depth=0) const;
    virtual bool operator==(const omuPrimitive &) const;
    virtual void Accept(omuPrimVisitor *);
    virtual omuPrimitive  *Copy () const;
    virtual QString TypeString() const; // used in TypeErrorExceptions.
    
    // virtual cow_ListString PermissibleValues() const;
    virtual cowMapString2Uint PermissibleValues() const;
    // For error message 
    QString PermissibleValuesAsString() const;

    struct PrimEnumTableEl
    {
        const char *name;
        int value;
    };

    static void CowDtor(clsIntCOW* cow);

protected:
    QString stringValue;

public:

    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

public:

    // Messaging/Database interface
    omuPrimEnumBase(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:
    clsUid m_ClsUid;
};

COWCOW2_DECL(omuPrimEnumBase, cowVirtual);


//
// Template implementation which derives from this the base class
// this template it used to implement the the symbolic constant objects
//
template <class Enum,int Inst>
class omuPrimEnum : public  omuPrimEnumBase
{
  public:
    omuPrimEnum() 
      : omuPrimEnumBase()
    {};

    omuPrimEnum(Enum val);

    omuPrimEnum(const omuPrimEnumBase &val);

    omuPrimEnum(const char* str);
    omuPrimEnum (const QString& str);

    omuPrimEnum(const clsReadVisitor& rv);

    virtual ~omuPrimEnum();
    virtual bool SetValue(const QString&);   // set value from name
    virtual bool SetValue(const char*);   // set value from name
    bool SetValue(Enum);
    Enum GetValue() {return value;}

    operator Enum() const { return value; }
    bool operator==(Enum rhs) const { return ((Enum)*this == rhs); }
    bool operator!=(Enum rhs) const { return ((Enum)*this != rhs); }
    virtual bool operator==(const omuPrimitive &p) const;
    virtual omuPrimitive  *Copy () const;

    virtual cowMapString2Uint PermissibleValues() const;

    static const char* Name(int index);
    static Enum Value(int index);

  private:
    // the table pointer is borrowed, it is assumed that it is
    // a static table. The end of the table is indicated by a 
    // sentinal element where the name is a null pointer.
    static const omuPrimEnumBase::PrimEnumTableEl table[];
    Enum value;
};

// Macros

#define OMUPRIMENUM_DECL(TYPE,INST,NAME)\
typedef omuPrimEnum<TYPE,INST> NAME;\

#define OMUPRIMENUM_IMPL(TYPE,INST,NAME)\
template class omuPrimEnum<TYPE,INST>;

#endif  // #ifdef omu_PrimEnum_h
