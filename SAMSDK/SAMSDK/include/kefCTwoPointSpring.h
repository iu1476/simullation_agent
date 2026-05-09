/*   -*- mode: c++ -*-   */
#ifndef kefCTwoPointSpring_h
#define kefCTwoPointSpring_h

// Includes
// Forward declarations
class clsWriteVisitor;
class clsReadVisitor;
class clsClassRegistrar;

// Begin local includes
#include <kefCSpring.h>
#include <kefCSymConst.h>
#include <rgnCRegionPair.h>
#include <rgnCRegionList.h>

// Class definition
class kefCTwoPointSpring : public kefCSpring
{
public:
    kefCTwoPointSpring();

    // Services
    virtual kefCSpring* Copy() const;
    virtual void AssertValid() const;     // Consistency check
    virtual rgnCRegionList Regions(rgnCRegionType) const;
    virtual void SetRegions(const rgnCRegionList& regions);

    // Data members
    kefCSpringAxisTypeEnum axis;
    rgnCRegionPairArray regionPairs;
    static inline kefCSpringAxisTypeConst axisDef() { return kefC_NODAL_LINE; }

    static const char* constructorCmd();
    static const char* regionPairsCmd();
    static const char* axisCmd();
    static const char* dof1Cmd();
    static const char* dof2Cmd();

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();


    // DDB persistence
    kefCTwoPointSpring(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

private:
    clsUid m_ClsUid;
};

#endif  // kefCSpring_h