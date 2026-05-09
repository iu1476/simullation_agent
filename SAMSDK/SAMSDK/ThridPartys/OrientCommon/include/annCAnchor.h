// -*- Mode: C++ -*-
#ifndef annCAnchor_h
#define annCAnchor_h
//
// Begin local includes
//
#include <typTypeTag.h>
#include <clsUid.h>
#include <clsIntCOW.h>
#include <cowArrayCOW.h>

//
// Forward declarations
//
class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

//
// Class definition
//
// This class is an abstraction of an origin of some coordinate sytem.
// 
class annCAnchor
{
public:

    annCAnchor();

    // Destructor
    virtual ~annCAnchor();

    // Virtual copy.
    virtual annCAnchor* Copy() const = 0;

public: // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

    // DDB persistence
    annCAnchor(const clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);
    static void CowDtor(clsIntCOW* cow);

private:
    clsUid m_ClsUid;
};

COWARRAYCOW2_DECL(annCAnchor, cowVirtual);

#endif