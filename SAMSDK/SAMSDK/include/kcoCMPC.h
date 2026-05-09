/*   -*- mode: c++ -*-   */
#ifndef kcoCMPC_h
#define kcoCMPC_h

// Forward declarations
class cls_WriteVisitor;
class cls_ReadVisitor;
class cls_ClassRegistrar;

// Begin local includes
#include <BasicConstants.h>
#include <dtmCDatumRef.h>
#include <kcoCConstraint.h>
#include <rgnCRegion.h>
#include <rgnCRegionList.h>
#include <kcoCSymConst.h>
#include <clsUid.h>

class kcoCMPC: public kcoCConstraint
{
public:

    kcoCMPC();
    virtual kcoCConstraint* Copy() const;

    // Services
    virtual void AssertValid() const;     // Consistency check
    virtual rgnCRegionList Regions(rgnCRegionType) const;
    virtual rgnCRegionList ConstGetContactNodeSets() const;

    // Data members
    rgnCRegion surface;
    rgnCRegion refPoint;
    dtmCDatumRef csys;
    kcoCMPCTypeEnum mpcType;
    kcoCUserModeEnum userMode;
    int userType;

    static inline kcoCMPCTypeEnum mpcTypeDef();
    static const char* constructorCmd();
	static const char* setValuesCmd();
    static const char* surfaceCmd();
    static const char* refPointCmd();
    static const char* mpcTypeCmd();
    static const char* userModeCmd();
    static const char* csysCmd();
    static const char* userTypeCmd();

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    // DDB persistence
    kcoCMPC( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );

private:
    clsUid m_ClsUid;

};

inline kcoCMPCTypeEnum kcoCMPC::mpcTypeDef()
{
    return kcoCBEAM_MPC;
}
#endif /* kcoC_MPC_h */
