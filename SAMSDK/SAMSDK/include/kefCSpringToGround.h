/*   -*- mode: c++ -*-   */
#ifndef kefCSpringToGround_h
#define kefCSpringToGround_h

// Includes
// Forward declarations
class clsWriteVisitor;
class clsReadVisitor;
class clsClassRegistrar;

// Begin local includes
#include <kefCSpring.h>
#include <rgnCRegion.h>
#include <rgnCRegionList.h>

// Class definition
class kefCSpringToGround : public kefCSpring
{
public:
    kefCSpringToGround();

    // Services
    virtual kefCSpring* Copy() const;
    virtual void AssertValid() const;     // Consistency check
    virtual rgnCRegionList Regions(rgnCRegionType) const;
    virtual void SetRegions(const rgnCRegionList& regions);

    // Data members
    rgnCRegion region;

    static const char* constructorCmd();
    static const char* regionCmd();
    static const char* dof1Cmd();

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();


    // DDB persistence
    kefCSpringToGround(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

private:
    clsUid m_ClsUid;
};

#endif  // kefCSpring_h