#ifndef clsxpString_h
#define clsxpString_h

// Begin local includes

#include <QString>

#include <clsUid.h>
#include <clsCowTypeTable.h>

// End local includes

class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

class clsxpString : public QString
{
public:
    inline clsxpString() {};
    inline clsxpString(const QString& rhs) : QString(rhs) {};

    typTypeTag DynTypeId() const;
    static typTypeTag TypeId() { return TYP_TIX_cowString; }

    // Messaging/Database interface
    clsxpString(const clsReadVisitor& rv);
    void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:
    clsUid m_ClsUid;
};

#endif