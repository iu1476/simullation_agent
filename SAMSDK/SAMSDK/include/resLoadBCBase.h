#ifndef resLoadBCBase_h
#define resLoadBCBase_h

// Begin local includes
#include <QString>
#include <resLoadBCDescShortcut.h>
#include <utfResEnum.h>
#include <cowArrayCOW.h>

#include <clsUid.h>

// Forward declarations
class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

class resLoadBCBase
{
public:
    resLoadBCBase(const resLoadBCDescriptionShortcut& loadbcDescription);

    const resLoadBCDescriptionShortcut& ConstLoadBCDescription() const { return lbcDescription; }

    virtual ~resLoadBCBase();

    resStorageTypeEnm StorageType() const { return storageType; }
    void SetStorageType(resStorageTypeEnm store) { storageType = store; }

    int Key() const { return key; }

    virtual resLoadBCBase* Copy() const = 0;

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    virtual void Allocate() = 0;

    // DDB interface
    resLoadBCBase(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

protected:
    resStorageTypeEnm storageType;
    int key;
    resLoadBCDescriptionShortcut lbcDescription;

private:
    clsUid m_ClsUid;
};

COWARRAYCOW2_DECL(resLoadBCBase, cowVirtual);

#endif