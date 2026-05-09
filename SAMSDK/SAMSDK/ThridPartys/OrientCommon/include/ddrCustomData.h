#ifndef ddrCustomData_h
#define ddrCustomData_h

// Begin local includes
#include <cowArrayCOW.h>
#include <typTypeTag.h>
#include <clsUid.h>

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class ddrCustomData
{
public:
    ddrCustomData();
    virtual ~ddrCustomData();

    virtual ddrCustomData* Copy() const = 0;

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    ddrCustomData(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const = 0;
    static void InitializeMetadata(clsClassRegistrar& reg);

private:
    clsUid m_ClsUid;
};

COWARRAYCOW2_DECL(ddrCustomData, cowVirtual);

#endif