#ifndef ddrResult_h
#define ddrResult_h

// Begin local includes
#include <cowArrayCOW.h>
#include <typTypeTag.h>
#include <clsUid.h>
#include <clsIntCOW.h>

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class ddrResult
{
public:
    ddrResult();
    virtual ~ddrResult();

    virtual ddrResult* Copy() const = 0;

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    ddrResult(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

private:
    clsUid m_ClsUid;
};

COWARRAYCOW2_DECL(ddrResult, cowVirtual);

#endif