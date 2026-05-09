/* -*- mode: c++ -*- */
#ifndef prtFXDirn_h
#define prtFXDirn_h

// Begin local includes

#include <gslPersistentVector.h>
#include <typTypeTag.h>
#include <idbUtils.h>
#include <gslPlane.h>
#include <omuPrimEnum.h>
#include <clsUid.h>

class ftrFeature;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

//
// Constants
//
// Method types
enum ftrDirMethod 
{ 
    FROC_VECTOR, 
    FROC_PLANE 
};

//
// Class definition
//

class prtFXDirn
{
public:
    // Constructors, Destructor
    // FROC_VECTOR method
    prtFXDirn(const gslVector&);

     // ftrFROM_FACE method
    prtFXDirn(bool);

    // the only one who should really call next one is ifilt constructor
    prtFXDirn() : _ok(false), _flip(false) { }

    ~prtFXDirn();

    // Operators 

    bool operator==(const prtFXDirn&) const;
    bool operator!=(const prtFXDirn&) const;

    // Member functions

    bool Regenerate(const gslPlane&);
    bool RegenerateFromPlane(const gslPlane&);

    const gslVector& Direction() const;

    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;

    static typTypeTag      TypeId();


    prtFXDirn* DeepCopy() const 
    {
        return (prtFXDirn*)DDBDeepCopyPtr(this, DynTypeId());
    }


    // Variables.  MUST be declared const since they're public

protected:

private:
    gslPersistentVector  _direction; // 8, 1
    ftrDirMethod         _method; // 56, 14
    bool                  _flip; // 60

    bool                  _ok; // 61

public:

    // Messaging/Database interface
    prtFXDirn(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

typedef omuPrimEnum<ftrDirMethod, 1> prtFDirMethodConst;


#endif  // #ifdef prtF_XDirn_h