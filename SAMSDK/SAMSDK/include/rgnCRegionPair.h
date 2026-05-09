/*   -*- mode: c++ -*-   */
#ifndef rgnCRegionPair_h
#define rgnCRegionPair_h


// Includes

// Begin local includes
#include <rgnCRegion.h>
#include <clsxo1DArrayList.h>
#include <clsUid.h>

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

enum rgnCGroundEnum
{
    rgnC_NOT_GROUND = 0,
    rgnC_GROUND
};

typedef omuPrimEnum<rgnCGroundEnum, 1> rgnCGroundConst;

class rgnCRegionPair
{
public:
    rgnCRegionPair();
    rgnCRegionPair(const rgnCRegion& r1, const rgnCRegion& r2,
        const bool gr1 = false, const bool gr2 = false, const bool supr = false);

    // members
    rgnCRegion region1;
    rgnCRegion region2;
    bool ground1, ground2, suppress;

    bool operator==(const rgnCRegionPair& p) const;
    bool operator!=(const rgnCRegionPair& p) const { return !(*this == p); }

    // Messaging/database interface

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    // DDB persistence
    rgnCRegionPair(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

private:
    clsUid m_ClsUid;
};


// Array of pairs
CLSxo1DARRAYLIST_DECL(rgnCRegionPair, rgnCRegionPairArray);

#endif /* rgnCRegionPair_h */