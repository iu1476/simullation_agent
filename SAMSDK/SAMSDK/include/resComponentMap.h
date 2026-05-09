#ifndef resComponentMap_h
#define resComponentMap_h

// Begin local includes
#include <cowCOW.h>
//#include <cow_Map.h>
#include <QString>
#include <utfResEnum.h>
#include <typTypeTag.h>

#include <clsUid.h>
#include <clsIntCOW.h>

#include <resComponentEnmPEMap.h>

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class resComponentMap
{
    friend class resComponentMapIT;

public:
    inline resComponentMap() : m_ClsUid(clsUid::AllocateUid()) {};

    inline bool Remove(const QString& key) { return map.Remove(key); };
    inline bool Insert(const QString& key, const resComponentEnm& value) { return map.Insert(key, resComponentEnmPE(value)); };

    inline resComponentEnm ConstGet(const QString& key) const { return map.ConstGet(key); };
    //inline resComponentEnm Get(const QString& key) { return map.Get(key).GetValue(); };

    inline bool IsMember(const QString& key) const { return map.IsMember(key); };

    inline int Size() const { return map.Size(); };

    //inline bool IsEmpty() const { return map.IsEmpty(); };

    //inline void Clear() { map.Clear(); };

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    // Database interface
    resComponentMap(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    static void InitializeMetadata(clsClassRegistrar& reg);

    bool operator==(const resComponentMap& rhs) const;

private:
    resComponentEnmPEMap map;

    clsUid m_ClsUid;
};

COWCOW_DECL(resComponentMap);

class resComponentMapIT
{
public:
    resComponentMapIT(const resComponentMap& compMap) : iter(compMap.map) {};

    void First() { iter.First(); };
    void Next() { iter.Next(); };
    bool IsDone() const { return iter.IsDone(); };

    resComponentEnm CurrentValue() const { return resComponentEnm(iter.CurrentValue()); };
    const QString& CurrentKey() const { return iter.CurrentKey(); };

private:
    resComponentEnmPEMapIT iter;
};

#endif