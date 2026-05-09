/* -*- mode: c++ -*- */
#ifndef omuPrimPath_h
#define omuPrimPath_h

//
// Begin Local Includes
//
#include <omuPrimitive.h>
#include <clsxpListString.h>

//
// Forward Declarations
//

//
// Class definition
//

class omuPrimPath : public omuPrimitive
{
  public:
    // Constructors, Destructor

    omuPrimPath(cowListString context,char conType);
    omuPrimPath(cowListString context);
    omuPrimPath();

    virtual ~omuPrimPath();

    //
    // From the base class
    //
    virtual QString AsString(int depth=0) const;
    virtual bool operator==(const omuPrimitive &) const;
    virtual QString TypeString() const; // used in TypeErrorExceptions.

    cowListString PathContext() const { return context; }
    //
    // Visitor Accept method
    //
    virtual void Accept(omuPrimVisitor *);

    //  nedded to support cow_List of omu primitive cows
    virtual omuPrimitive  *Copy () const;

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();


    // Type methods indicating type of object identified by the context

    bool IsContextType(char _c)const {return contextType == _c; }
    char ContextType() const {return contextType;}

private:
    clsxpListString context;
    char contextType;

public:

    // Messaging/Database interface
    omuPrimPath(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:
    clsUid m_ClsUid;
};


#endif  // #ifdef omu_PrimPath_h
