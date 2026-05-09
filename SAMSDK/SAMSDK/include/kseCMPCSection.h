#ifndef kseCMPCSection_h
#define kseCMPCSection_h

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// Begin local includes
#include <kseCSection.h>
#include <omuPrimEnum.h>
#include <clsUid.h>
#include <QString>

class kseCMPCSection : public kseCSection
{
public:
    kseCMPCSection();

    enum MPCTypeEnum {BEAM_MPC, TIE_MPC, LINK_MPC,PIN_MPC,ELBOW_MPC, USER_DEFINED };
    enum UserModeEnum { DOF_MODE, NODE_MODE };
    // Methods
    virtual void AssertValid() const;
    static const char* mpcTypeCmd();
    static const char* userModeCmd();
    static const char* userTypeCmd();
    static const char* constructorCmd();
    virtual kseCSection* Copy() const;

    // ODB database interface
    kseCMPCSection(const clsReadVisitor& rv);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    // Data members
    MPCTypeEnum mpcType;
    UserModeEnum userMode;
    int userType;

    const QString GetTypeString() const;

private:
    clsUid m_ClsUid; // ODB database id

};

typedef omuPrimEnum<kseCMPCSection::MPCTypeEnum,1> kseCMPCTypeConst;
typedef omuPrimEnum<kseCMPCSection::UserModeEnum,1> kseCUserModeConst;

#endif // kseCMPCSection_h
