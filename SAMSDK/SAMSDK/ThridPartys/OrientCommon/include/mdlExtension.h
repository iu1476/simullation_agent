/* -*- mode: c++ -*- */
#ifndef mdlExtension_h
#define mdlExtension_h

// Begin local includes
#include <typTypeTag.h>
#include <cowArrayCOW.h>
#include <clsIntCOW.h>
#include <clsUid.h>

// Forward declaration
class mdlExtension;
class clsWriteVisitor;
class clsReadVisitor;
class clsClassRegistrar;
// typedefs
COWARRAYCOW2_DECL(mdlExtension, cowVirtual);


//
// Class definition
//
class mdlExtension
{
  public:
    /// Constructors:
    mdlExtension() {};
    virtual ~mdlExtension();
    
    /// Interface:
    virtual mdlExtension *Copy() const =  0;
    virtual mdlExtension& GetValue();
    virtual const mdlExtension& ConstGetValue() const;

public:

    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

    mdlExtension(const clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);
    static void CowDtor(clsIntCOW* cow);
    virtual void NewUid();

private:
    clsUid m_ClsUid;
};

#endif
