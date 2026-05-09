#ifndef bdoEOReference_h
#define bdoEOReference_h

#include <bdoTypes.h>
#include <typTypeTag.h>
#include <QString>
#include <clsxo1DArrayList.h>
#include <clsUid.h>

class bdoEOReference;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

CLSxo1DARRAYLIST_DECL(bdoEOReference, bdoEOReferenceArray);

class bdoEOReference
{
public:

    QString eoType;
    QString eoName;
    bdoEOReference(const QString& eoType, const QString& eoName);
    bdoEOReference() {};

    virtual ~bdoEOReference() {};

    static void Delete(bdoEOReferenceArray& arr, const QString& eoType, const QString& eoName);

    static bool Contains(const bdoEOReferenceArray& arr, const QString& eoType);

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();



public:

    // Messaging/Database interface
    bdoEOReference(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

#endif
