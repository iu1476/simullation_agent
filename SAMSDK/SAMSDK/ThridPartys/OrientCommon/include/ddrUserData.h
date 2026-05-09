#ifndef ddrUserData_h
#define ddrUserData_h

// Begin local includes
#include <cowArrayCOW.h>
#include <typTypeTag.h>
#include <clsUid.h>

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class ddrUserData
{
public:
    ddrUserData();
    virtual ~ddrUserData();

    virtual ddrUserData* Copy() const = 0;

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    ddrUserData(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const = 0;
    static void InitializeMetadata(clsClassRegistrar& reg);

private:
    clsUid m_ClsUid;
};

COWARRAYCOW2_DECL(ddrUserData, cowVirtual);

#endif