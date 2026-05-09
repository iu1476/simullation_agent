#ifndef resComponentEnmPEMap_h
#define resComponentEnmPEMap_h

// Begin local includes
#include <cowMap.h>

#include <utfResEnum.h>

#include <clsUid.h>
#include <clsTypeTable.h>
#include <clsCollectionType.h>
#include <clsFieldHandle.h>

// End local includes

COWMAP_ITER_DECL(QString, resComponentEnmPE, resCEPM);

class clsReadVisitor;
class clsWriteVisitor;

class resComponentEnmPEMap
{
    friend class resComponentEnmPEMapIT;

public:
    inline resComponentEnmPEMap() : m_ClsUid(clsUid::AllocateUid()) {};

    resComponentEnmPEMap(const clsReadVisitor& rv);
    void DBWrite(const clsWriteVisitor& wv) const;

    // This list of methods may need to be extended.  I've only provided
    // what was used when this class was written.
    inline bool IsMember(const QString& key) const { return m_Map.IsMember(key); };
    inline const resComponentEnmPE& ConstGet(const QString& key) const { return m_Map.ConstGet(key); };

    inline bool Remove(const QString& key) { return m_Map.Remove(key); };
    inline bool Insert(const QString& key, const resComponentEnmPE& value) { return m_Map.Insert(key, value); };
    inline int Size() const { return m_Map.Size(); };

private:
    resCEPM m_Map;
    clsUid m_ClsUid;
};

class resComponentEnmPEMapIT
{
public:
    resComponentEnmPEMapIT(const resComponentEnmPEMap& map) : m_Iter(map.m_Map) {};

    void First() { m_Iter.First(); };
    void Next() { m_Iter.Next(); };
    bool IsDone() const { return m_Iter.IsDone(); };

    const resComponentEnmPE& CurrentValue() const { return m_Iter.CurrentValue(); };
    const QString& CurrentKey() const { return m_Iter.CurrentKey(); };

private:
    resCEPMIT m_Iter;
};

#define RES_ATTR_ComponentEnmPEMap(MEMBER) AddAttribute(#MEMBER, cls_ObjectT, TYP_TIX_clsMap, cls_ColMapString2ObjT) 
#define RES_ATTR_ComponentEnmPEMap_I(MEMBER) AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER), cls_ObjectT, TYP_TIX_clsMap, cls_ColMapString2ObjT)

#endif