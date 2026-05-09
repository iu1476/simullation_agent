#ifndef bdoTheory_h
#define bdoTheory_h


#include <bdoTypes.h>
#include <typTypeTag.h>
#include <clsUid.h>

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class bdoTheory
{
public:

    bdoSpace space; // 8, 2
    bdoAnalysis analysis; // 12, 3
    bdoType type; // 16, 4
    bool twistDof; // 20
    bool isSubstructure; // 21
    bdoTheory(const bdoSpace& = bdo_Unknown_Space,
        const bdoAnalysis& = bdo_Unknown_Analysis,
        const bdoType& = bdoType_None,
        const bool& = false,
        const bool& = false);

    virtual ~bdoTheory();

    void SetTwistDof(bool);
    void SetSubstructureFlag(bool);

    virtual typTypeTag     DynTypeId() const;

    static typTypeTag      TypeId();


public:

    // Messaging/Database interface
    bdoTheory(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

bool operator == (const bdoTheory& lhs, const bdoTheory& rhs);

#endif // !bdoTheory_h
