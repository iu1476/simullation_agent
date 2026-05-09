/*   -*- mode: c++ -*-   */
#ifndef modCModeStateInfo_h
#define modCModeStateInfo_h

// Begin local includes
#include <typTypeTag.h>
#include <clsUid.h>
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;
//
// Forward Declarations.
//
enum modCModeStateEnm 
{
    SUSPEND,
    RESUME,
    BACKUP,
    TERMINATE,
    CANCEL
};

//////// class modCModeStateInfo ////////
class modCModeStateInfo
{
public:
    virtual ~modCModeStateInfo();
    modCModeStateInfo(modCModeStateEnm _s, int _v)
        :   value(_v), modeState(_s)
    {

    }

    // Data Access functions
    int Value() const { return value; }
    modCModeStateEnm ModeState() const { return modeState; }

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    bool IsA(typTypeTag) const;
private:
    int value;
    modCModeStateEnm modeState;

public:
    // Messaging/Database interface
    modCModeStateInfo(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:
    clsUid m_ClsUid;
};

#endif /* modCModeStateInfo_h */