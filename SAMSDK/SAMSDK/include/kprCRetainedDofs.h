/*   -*- mode: c++ -*-   */
#ifndef kprCRetainedDofs_h
#define kprCRetainedDofs_h

///////////////////////////////////////////////////////////////////////////////
//
// Description:  Retained Nodal DOFs pairs and list definition
//

// Begin local includes

#include <clsxo1DArrayList.h>
#include <clsxp1DArrayListInt.h>
#include <cowListInt.h>
#include <rgnCRegion.h>

// Forward declarations

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// Class definition

class kprCRetainedDofs 
{
public:
    kprCRetainedDofs();
    kprCRetainedDofs(const rgnCRegion& region, 
                      const cowListInt& dofs);
    
    // Data members
    rgnCRegion region;
    clsxp1DArrayListInt dofs;
    
    // DDB pesistency
    kprCRetainedDofs(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    static typTypeTag TypeId();
    virtual typTypeTag DynTypeId() const;

private:
    clsUid m_ClsUid; // object identifier for odb
};

CLSxo1DARRAYLIST_DECL(kprCRetainedDofs, kprCRetainedDofsList);

#endif /* kprCRetainedDofs_h */
